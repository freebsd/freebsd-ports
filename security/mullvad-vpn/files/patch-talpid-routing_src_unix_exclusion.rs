--- talpid-routing/src/unix/exclusion.rs.orig	2026-12-27 00:00:00 UTC
+++ talpid-routing/src/unix/exclusion.rs
@@ -0,0 +1,337 @@
+//! Routing table for programs that are excluded from the tunnel on FreeBSD.
+//!
+//! Excluded programs are started by `mullvad-exclude`. They use a separate routing table (FIB, see
+//! setfib(2)), and belong to a group that is allowed to bypass the tunnel by the firewall. The
+//! table is a copy of the main routing table without the default routes through the tunnel.
+
+use super::imp::{Error, Result};
+use std::{
+    collections::HashSet,
+    ffi::CStr,
+    fs, io,
+    net::{Ipv4Addr, Ipv6Addr},
+    ptr,
+};
+use tokio::process::Command;
+
+const ROUTE_CMD: &str = "/sbin/route";
+const NETSTAT_CMD: &str = "/usr/bin/netstat";
+
+/// Group of excluded programs. Also used by `mullvad-exclude`.
+const GROUP_NAME: &CStr = c"mullvad-exclude";
+
+/// Contains the number of the routing table. Also used by `mullvad-exclude`. The number of tables
+/// cannot be reduced, so this is kept until the directory is cleared when the system starts.
+const FIB_PATH: &str = "/var/run/mullvad-vpn-exclude.fib";
+
+const FIBS_SYSCTL: &CStr = c"net.fibs";
+
+/// Return the group of excluded programs, unless it does not exist.
+pub fn group_id() -> Option<u32> {
+    let mut group = std::mem::MaybeUninit::<libc::group>::uninit();
+    let mut buffer = vec![0u8; 16 * 1024];
+    let mut result = ptr::null_mut();
+    // SAFETY: All pointers are valid, and the length of the buffer is correct.
+    let status = unsafe {
+        libc::getgrnam_r(
+            GROUP_NAME.as_ptr(),
+            group.as_mut_ptr(),
+            buffer.as_mut_ptr().cast(),
+            buffer.len(),
+            &raw mut result,
+        )
+    };
+    if status != 0 || result.is_null() {
+        return None;
+    }
+    // SAFETY: `result` points to `group`, which was initialized.
+    Some(unsafe { (*result).gr_gid })
+}
+
+/// Return whether programs can be excluded from the tunnel.
+pub fn is_supported() -> bool {
+    group_id().is_some() && recorded_fib().is_some()
+}
+
+/// Return the routing table that was set up earlier, if it exists.
+fn recorded_fib() -> Option<u32> {
+    let fib = fs::read_to_string(FIB_PATH).ok()?.trim().parse().ok()?;
+    (fib > 0 && fib < number_of_fibs().ok()?).then_some(fib)
+}
+
+fn number_of_fibs() -> io::Result<u32> {
+    let mut value: libc::c_uint = 0;
+    let mut length = size_of_val(&value);
+    // SAFETY: `value` is valid for writes of `length` bytes.
+    let status = unsafe {
+        libc::sysctlbyname(
+            FIBS_SYSCTL.as_ptr(),
+            (&raw mut value).cast(),
+            &raw mut length,
+            ptr::null(),
+            0,
+        )
+    };
+    if status == 0 {
+        Ok(value)
+    } else {
+        Err(io::Error::last_os_error())
+    }
+}
+
+fn set_number_of_fibs(value: libc::c_uint) -> io::Result<()> {
+    // SAFETY: `value` is valid for reads of its size.
+    let status = unsafe {
+        libc::sysctlbyname(
+            FIBS_SYSCTL.as_ptr(),
+            ptr::null_mut(),
+            ptr::null_mut(),
+            (&raw const value).cast(),
+            size_of_val(&value),
+        )
+    };
+    if status == 0 {
+        Ok(())
+    } else {
+        Err(io::Error::last_os_error())
+    }
+}
+
+/// An entry of a routing table, as printed by netstat(1).
+#[derive(Debug, Clone, PartialEq, Eq, Hash)]
+struct TableEntry {
+    destination: String,
+    gateway: String,
+    interface: String,
+    is_host: bool,
+    is_reject: bool,
+}
+
+impl TableEntry {
+    /// Interface routes have to exist before a gateway can be reached.
+    fn has_gateway(&self) -> bool {
+        !self.is_reject && !self.gateway.starts_with("link#")
+    }
+
+    /// Arguments for `route add` and `route delete`.
+    fn route_args(&self, ipv6: bool) -> Vec<&str> {
+        let family = if ipv6 { "-inet6" } else { "-inet" };
+        let kind = if self.is_host { "-host" } else { "-net" };
+        let mut args = vec![family, kind, &self.destination];
+        if self.is_reject {
+            args.extend([if ipv6 { "::1" } else { "127.0.0.1" }, "-reject"]);
+        } else if self.has_gateway() {
+            args.push(&self.gateway);
+        } else {
+            args.extend(["-interface", &self.interface]);
+        }
+        args
+    }
+}
+
+/// The routing table for excluded programs.
+pub(super) struct ExclusionTable {
+    fib: String,
+    /// The wanted and the actual routes after the last change, for IPv4 and IPv6.
+    synced: [Option<(HashSet<TableEntry>, HashSet<TableEntry>)>; 2],
+}
+
+impl ExclusionTable {
+    /// Reuse the routing table of an earlier run, or add one to the system.
+    pub fn new() -> io::Result<Self> {
+        let fib = match recorded_fib() {
+            Some(fib) => fib,
+            None => {
+                // The existing ones may be in use for other purposes.
+                let fib = number_of_fibs()?;
+                // Write the file first, so that not every attempt adds a table if this fails.
+                fs::write(FIB_PATH, format!("{fib}\n"))?;
+                set_number_of_fibs(fib + 1).inspect_err(|_| {
+                    let _ = fs::remove_file(FIB_PATH);
+                })?;
+                fib
+            }
+        };
+        log::debug!("Using routing table {fib} for excluded programs");
+        Ok(Self {
+            fib: fib.to_string(),
+            synced: [None, None],
+        })
+    }
+
+    /// Copy the main routing table, except for the default routes through the tunnel.
+    pub async fn sync(&mut self) -> Result<()> {
+        for ipv6 in [false, true] {
+            let mut wanted = read_table(None, ipv6).await?;
+            wanted.retain(|entry| !is_half_default(&entry.destination));
+            let current = read_table(Some(&self.fib), ipv6).await?;
+            if wanted == current {
+                continue;
+            }
+            // Changes of this table are announced as well. Do not try again and again if there is a
+            // route that cannot be copied.
+            if let Some((last_wanted, last_current)) = &self.synced[usize::from(ipv6)]
+                && *last_wanted == wanted
+                && *last_current == current
+            {
+                continue;
+            }
+
+            for entry in current.difference(&wanted) {
+                self.run("delete", entry, ipv6).await?;
+            }
+            let mut missing: Vec<_> = wanted.difference(&current).collect();
+            missing.sort_by_key(|entry| entry.has_gateway());
+            for entry in missing {
+                self.run("add", entry, ipv6).await?;
+            }
+            let current = read_table(Some(&self.fib), ipv6).await?;
+            self.synced[usize::from(ipv6)] = Some((wanted, current));
+        }
+        Ok(())
+    }
+
+    async fn run(&self, command: &str, entry: &TableEntry, ipv6: bool) -> Result<()> {
+        let output = Command::new(ROUTE_CMD)
+            .args(["-n", command])
+            .args(entry.route_args(ipv6))
+            .args(["-fib", &self.fib])
+            .env("LC_ALL", "C")
+            .output()
+            .await
+            .map_err(Error::RunRoute)?;
+        if !output.status.success() {
+            // Expected if the interface was removed in the meantime.
+            log::debug!(
+                "Failed to {command} route to {} for excluded programs: {}",
+                entry.destination,
+                String::from_utf8_lossy(&output.stderr).trim()
+            );
+        }
+        Ok(())
+    }
+}
+
+async fn read_table(fib: Option<&str>, ipv6: bool) -> Result<HashSet<TableEntry>> {
+    let mut command = Command::new(NETSTAT_CMD);
+    command.args(["-rnW", "-f", if ipv6 { "inet6" } else { "inet" }]);
+    if let Some(fib) = fib {
+        command.args(["-F", fib]);
+    }
+    let output = command
+        .env("LC_ALL", "C")
+        .output()
+        .await
+        .map_err(Error::RunNetstat)?;
+    if !output.status.success() {
+        return Err(Error::Netstat(
+            String::from_utf8_lossy(&output.stderr).trim().to_owned(),
+        ));
+    }
+    Ok(parse_table(&String::from_utf8_lossy(&output.stdout)))
+}
+
+/// Parse the output of `netstat -rnW`.
+fn parse_table(output: &str) -> HashSet<TableEntry> {
+    output
+        .lines()
+        .skip_while(|line| !line.starts_with("Destination"))
+        .skip(1)
+        .filter_map(|line| {
+            // Destination, Gateway, Flags, Nhop#, Mtu, Netif and optionally Expire
+            let mut words = line.split_whitespace();
+            let destination = words.next()?.to_owned();
+            let gateway = words.next()?.to_owned();
+            let flags = words.next()?;
+            let interface = words.nth(2)?.to_owned();
+            // Skip routes that were created by redirects.
+            if !flags.contains('U') || flags.contains('D') {
+                return None;
+            }
+            let is_reject = flags.contains('R') || flags.contains('B');
+            Some(TableEntry {
+                destination,
+                // The next hop of these routes is meaningless, and not preserved by the copy.
+                gateway: if is_reject { String::new() } else { gateway },
+                interface: if is_reject { String::new() } else { interface },
+                is_host: flags.contains('H'),
+                is_reject,
+            })
+        })
+        .collect()
+}
+
+/// See `split_default`.
+fn is_half_default(destination: &str) -> bool {
+    let Some((address, "1")) = destination.split_once('/') else {
+        return false;
+    };
+    address.parse::<Ipv4Addr>().is_ok() || address.parse::<Ipv6Addr>().is_ok()
+}
+
+#[cfg(test)]
+mod test {
+    use super::*;
+
+    const IPV4_TABLE: &str = "\
+Routing tables
+
+Internet:
+Destination        Gateway            Flags   Nhop#    Mtu            Netif Expire
+0.0.0.0/1          link#3             US          5   1380             tun0
+default            192.0.2.1          UGS         4   1500              em0
+10.64.0.1          link#3             UHS         5   1380             tun0
+192.0.2.0/24       link#1             U           2   1500              em0
+198.51.100.1       192.0.2.7          UGHD        9   1500              em0   3600
+";
+
+    fn args(output: &str, ipv6: bool) -> HashSet<String> {
+        parse_table(output)
+            .iter()
+            .map(|entry| entry.route_args(ipv6).join(" "))
+            .collect()
+    }
+
+    #[test]
+    fn parse_ipv4_table() {
+        let expected = [
+            "-inet -net 0.0.0.0/1 -interface tun0",
+            "-inet -net default 192.0.2.1",
+            "-inet -host 10.64.0.1 -interface tun0",
+            "-inet -net 192.0.2.0/24 -interface em0",
+        ];
+        assert_eq!(
+            args(IPV4_TABLE, false),
+            expected.map(str::to_owned).into_iter().collect()
+        );
+    }
+
+    #[test]
+    fn parse_ipv6_table() {
+        let output = "\
+Destination            Gateway            Flags   Nhop#    Mtu     Netif Expire
+::/96                  link#2             URS         4  16384       lo0
+default                fe80::1%em0        UGS         5   1500       em0
+fe80::%em0/64          link#1             U           3   1500       em0
+";
+        let expected = [
+            "-inet6 -net ::/96 ::1 -reject",
+            "-inet6 -net default fe80::1%em0",
+            "-inet6 -net fe80::%em0/64 -interface em0",
+        ];
+        assert_eq!(
+            args(output, true),
+            expected.map(str::to_owned).into_iter().collect()
+        );
+    }
+
+    #[test]
+    fn detect_half_default_routes() {
+        for destination in ["0.0.0.0/1", "128.0.0.0/1", "::/1", "8000::/1"] {
+            assert!(is_half_default(destination));
+        }
+        for destination in ["default", "10.0.0.0/8", "::1", "::/96", "10.64.0.1"] {
+            assert!(!is_half_default(destination));
+        }
+    }
+}
