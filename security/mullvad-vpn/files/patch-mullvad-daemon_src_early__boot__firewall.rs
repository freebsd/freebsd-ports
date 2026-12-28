--- mullvad-daemon/src/early_boot_firewall.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-daemon/src/early_boot_firewall.rs
@@ -14,7 +14,10 @@ pub async fn initialize_firewall() -> Result<(), Error
 }
 
 pub async fn initialize_firewall() -> Result<(), Error> {
+    #[cfg(target_os = "linux")]
     let mut firewall = Firewall::new(mullvad_types::TUNNEL_FWMARK, None, None)?;
+    #[cfg(target_os = "freebsd")]
+    let mut firewall = Firewall::new()?;
     let allow_lan = get_allow_lan().await.unwrap_or_else(|err| {
         log::info!(
             "Not allowing LAN traffic due to failing to read settings: {}",
