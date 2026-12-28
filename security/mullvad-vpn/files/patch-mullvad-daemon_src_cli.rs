--- mullvad-daemon/src/cli.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-daemon/src/cli.rs
@@ -54,7 +54,7 @@ pub struct CommandFlags {
     register_service: bool,
 
     /// Initialize firewall to be used during early boot and exit
-    #[cfg(target_os = "linux")]
+    #[cfg(any(target_os = "linux", target_os = "freebsd"))]
     #[arg(long)]
     initialize_early_boot_firewall: bool,
 
@@ -79,7 +79,7 @@ pub enum Command {
     Daemon,
 
     /// Initialize firewall to be used during early boot and exit
-    #[cfg(target_os = "linux")]
+    #[cfg(any(target_os = "linux", target_os = "freebsd"))]
     InitializeEarlyBootFirewall,
 
     /// Run the daemon as a system service.
@@ -98,7 +98,7 @@ impl From<CommandFlags> for Command {
 impl From<CommandFlags> for Command {
     fn from(f: CommandFlags) -> Self {
         let command_flags = [
-            #[cfg(target_os = "linux")]
+            #[cfg(any(target_os = "linux", target_os = "freebsd"))]
             (
                 f.initialize_early_boot_firewall,
                 Command::InitializeEarlyBootFirewall,
