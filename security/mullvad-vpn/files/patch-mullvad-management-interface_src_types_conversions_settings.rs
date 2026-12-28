--- mullvad-management-interface/src/types/conversions/settings.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-management-interface/src/types/conversions/settings.rs
@@ -24,7 +24,7 @@ impl From<&mullvad_types::settings::Settings> for prot
                 apps,
             })
         };
-        #[cfg(target_os = "linux")]
+        #[cfg(any(target_os = "linux", target_os = "freebsd"))]
         let split_tunnel = None;
 
         Self {
