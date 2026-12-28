--- talpid-dns/src/freebsd.rs.orig	2026-12-27 00:00:00 UTC
+++ talpid-dns/src/freebsd.rs
@@ -0,0 +1,151 @@
+//! DNS monitor for FreeBSD, using resolvconf(8) from the base system.
+
+use crate::ResolvedDnsConfig;
+use std::{
+    fs,
+    io::{self, Write},
+    net::IpAddr,
+    process::{Command, Output, Stdio},
+};
+
+const RESOLVCONF_CMD: &str = "/sbin/resolvconf";
+const RESOLV_CONF_PATH: &str = "/etc/resolv.conf";
+
+/// The key does not contain the interface name, so that a leftover entry can be removed after an
+/// unclean exit.
+const RECORD_KEY: &str = "mullvad";
+
+pub type Result<T> = std::result::Result<T, Error>;
+
+/// Errors that can happen in the FreeBSD DNS monitor
+#[derive(thiserror::Error, Debug)]
+pub enum Error {
+    /// Failed to run resolvconf(8)
+    #[error("Failed to run resolvconf(8)")]
+    RunResolvconf(#[source] io::Error),
+
+    /// resolvconf(8) reported an error
+    #[error("resolvconf(8) failed: {0}")]
+    Resolvconf(String),
+
+    /// Failed to read /etc/resolv.conf
+    #[error("Failed to read {RESOLV_CONF_PATH}")]
+    ReadResolvConf(#[source] io::Error),
+
+    /// The configuration was accepted, but it has no effect
+    #[error("{RESOLV_CONF_PATH} is not managed by resolvconf(8), check resolvconf.conf(5)")]
+    NotManaged,
+}
+
+pub struct DnsMonitor {
+    is_set: bool,
+}
+
+impl super::DnsMonitorT for DnsMonitor {
+    type Error = Error;
+
+    fn new() -> Result<Self> {
+        // Clean up after a previous instance that did not exit properly.
+        if let Err(error) = delete_record() {
+            log::warn!("Failed to remove a stale DNS configuration: {error}");
+        }
+        Ok(DnsMonitor { is_set: false })
+    }
+
+    fn set(&mut self, _interface: &str, config: ResolvedDnsConfig) -> Result<()> {
+        let servers: Vec<IpAddr> = config.addresses().collect();
+        if servers.is_empty() {
+            return self.reset();
+        }
+        add_record(&servers)?;
+        self.is_set = true;
+
+        let resolv_conf = fs::read_to_string(RESOLV_CONF_PATH).map_err(Error::ReadResolvConf)?;
+        if !is_applied(&resolv_conf, &servers) {
+            return Err(Error::NotManaged);
+        }
+        Ok(())
+    }
+
+    fn reset(&mut self) -> Result<()> {
+        if self.is_set {
+            delete_record()?;
+            self.is_set = false;
+        }
+        Ok(())
+    }
+}
+
+fn add_record(servers: &[IpAddr]) -> Result<()> {
+    let record: String = servers
+        .iter()
+        .map(|server| format!("nameserver {server}\n"))
+        .collect();
+
+    // The record is exclusive (-x), so the servers of other interfaces are not used while it is
+    // in place, even if they are updated.
+    let mut child = Command::new(RESOLVCONF_CMD)
+        .args(["-a", RECORD_KEY, "-m", "0", "-x"])
+        .stdin(Stdio::piped())
+        .stdout(Stdio::null())
+        .stderr(Stdio::piped())
+        .spawn()
+        .map_err(Error::RunResolvconf)?;
+    let mut stdin = child.stdin.take().expect("stdin is piped");
+    stdin
+        .write_all(record.as_bytes())
+        .map_err(Error::RunResolvconf)?;
+    drop(stdin);
+    check(child.wait_with_output().map_err(Error::RunResolvconf)?)
+}
+
+fn delete_record() -> Result<()> {
+    let output = Command::new(RESOLVCONF_CMD)
+        .args(["-f", "-d", RECORD_KEY])
+        .output()
+        .map_err(Error::RunResolvconf)?;
+    check(output)
+}
+
+fn check(output: Output) -> Result<()> {
+    if output.status.success() {
+        return Ok(());
+    }
+    let stderr = String::from_utf8_lossy(&output.stderr).trim().to_owned();
+    Err(Error::Resolvconf(stderr))
+}
+
+/// Return whether resolv.conf(5) contains only the given servers, or only a local resolver, which
+/// is configured by resolvconf(8) as well.
+fn is_applied(resolv_conf: &str, servers: &[IpAddr]) -> bool {
+    let configured: Vec<IpAddr> = resolv_conf
+        .lines()
+        .filter_map(|line| line.trim().strip_prefix("nameserver"))
+        .filter_map(|address| address.trim().parse().ok())
+        .collect();
+    !configured.is_empty()
+        && configured
+            .iter()
+            .all(|address| address.is_loopback() || servers.contains(address))
+}
+
+#[cfg(test)]
+mod test {
+    use super::*;
+
+    #[test]
+    fn detect_foreign_servers() {
+        let servers = ["10.64.0.1".parse().unwrap()];
+        assert!(is_applied("nameserver 10.64.0.1\n", &servers));
+        assert!(is_applied(
+            "nameserver 127.0.0.1\noptions edns0\n",
+            &servers
+        ));
+        assert!(!is_applied("nameserver 192.0.2.53\n", &servers));
+        assert!(!is_applied(
+            "nameserver 10.64.0.1\nnameserver 192.0.2.53\n",
+            &servers
+        ));
+        assert!(!is_applied("search example.org\n", &servers));
+    }
+}
