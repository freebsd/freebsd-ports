--- talpid-tunnel/src/tun_provider/unix.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-tunnel/src/tun_provider/unix.rs
@@ -1,5 +1,6 @@ use std::os::fd::{AsRawFd, RawFd};
 use std::net::IpAddr;
 use std::os::fd::{AsRawFd, RawFd};
+#[cfg(not(target_os = "freebsd"))]
 use std::process::Command;
 
 use std::ops::Deref;
@@ -19,6 +20,16 @@ pub enum Error {
     #[error("Failed to set IPv6 address")]
     SetIpv6(#[source] std::io::Error),
 
+    /// Failed to create a tunnel interface
+    #[cfg(target_os = "freebsd")]
+    #[error("Failed to create a tunnel interface")]
+    CreateInterface(#[source] std::io::Error),
+
+    /// Failed to set IPv4 address using ifconfig(8)
+    #[cfg(target_os = "freebsd")]
+    #[error("Failed to set IPv4 address")]
+    Ifconfig(#[source] std::io::Error),
+
     /// Unable to open a tunnel device
     #[error("Unable to open a tunnel device")]
     CreateDevice(#[source] tun::Error),
@@ -57,6 +68,13 @@ impl UnixTunProvider {
                 // Routing is managed by the tunnel state machine
                 cfg.enable_routing(false);
             });
+            #[cfg(target_os = "freebsd")]
+            {
+                // Create a new interface instead of opening the first one that is not in use,
+                // which may belong to another program.
+                let name = freebsd::create_interface().map_err(Error::CreateInterface)?;
+                builder.config.tun_name(name);
+            }
             #[cfg(target_os = "linux")]
             {
                 if self.config.packet_information {
@@ -122,6 +140,9 @@ impl TunnelDeviceBuilder {
     /// Create a [`TunnelDevice`] from this builder.
     pub fn create(self) -> Result<TunnelDevice, Error> {
         let dev = tun::create_as_async(&self.config).map_err(Error::CreateDevice)?;
+        // Destroy the interface as soon as it is closed, even if the process is killed.
+        #[cfg(target_os = "freebsd")]
+        freebsd::set_transient(dev.as_raw_fd()).map_err(Error::CreateInterface)?;
         Ok(TunnelDevice { dev })
     }
 
@@ -161,7 +182,16 @@ impl TunnelDevice {
 impl TunnelDevice {
     pub(crate) fn set_ip(&mut self, ip: IpAddr) -> Result<(), Error> {
         match ip {
+            // NOTE: `Device::set_address` can only change an existing address on FreeBSD.
+            #[cfg(target_os = "freebsd")]
             IpAddr::V4(ipv4) => {
+                let ipv4 = ipv4.to_string();
+                freebsd::ifconfig(&[&self.get_name()?, "inet", &format!("{ipv4}/32"), &ipv4])
+                    .map_err(Error::Ifconfig)?;
+            }
+
+            #[cfg(not(target_os = "freebsd"))]
+            IpAddr::V4(ipv4) => {
                 self.dev.set_address(ipv4.into()).map_err(Error::SetIpv4)?;
             }
 
@@ -178,6 +208,18 @@ impl TunnelDevice {
                     .args([&device, "inet6", &ipv6, "alias"])
                     .output()
                     .map_err(Error::SetIpv6)?;
+                #[cfg(target_os = "freebsd")]
+                freebsd::ifconfig(&[
+                    &device,
+                    "inet6",
+                    &ipv6,
+                    "prefixlen",
+                    "128",
+                    "-ifdisabled",
+                    "no_dad",
+                    "alias",
+                ])
+                .map_err(Error::SetIpv6)?;
                 // ip -6 addr add <ipv6 address> dev <device>
                 #[cfg(target_os = "linux")]
                 Command::new("ip")
@@ -199,5 +241,36 @@ impl TunnelDevice {
 
     pub fn into_inner(self) -> AsyncDevice {
         self.dev
+    }
+}
+
+#[cfg(target_os = "freebsd")]
+mod freebsd {
+    use std::{ffi::c_int, io, os::fd::RawFd, process::Command};
+
+    const IFCONFIG_CMD: &str = "/sbin/ifconfig";
+
+    // From `net/if_tun.h`
+    nix::ioctl_write_ptr!(tunstransient, b't', 98, c_int);
+
+    /// Run ifconfig(8) and return its output.
+    pub fn ifconfig(args: &[&str]) -> io::Result<String> {
+        let output = Command::new(IFCONFIG_CMD).args(args).output()?;
+        if !output.status.success() {
+            return Err(io::Error::other(
+                String::from_utf8_lossy(&output.stderr).trim().to_owned(),
+            ));
+        }
+        Ok(String::from_utf8_lossy(&output.stdout).trim().to_owned())
+    }
+
+    pub fn create_interface() -> io::Result<String> {
+        ifconfig(&["tun", "create"])
+    }
+
+    pub fn set_transient(tun: RawFd) -> io::Result<()> {
+        // SAFETY: The descriptor refers to an open tun(4) device, and the pointer is valid.
+        unsafe { tunstransient(tun, &1) }?;
+        Ok(())
     }
 }
