--- crates/jcode-app-core/src/notifications.rs.orig	2026-12-31 00:00:00 UTC
+++ crates/jcode-app-core/src/notifications.rs	2027-01-01 16:00:00 UTC
@@ -800,7 +800,7 @@
             reap_notification_child(child);
         }
     }
-    #[cfg(target_os = "linux")]
+    #[cfg(any(target_os = "freebsd", target_os = "linux"))]
     {
         let _ = (subtitle, sound);
         if let Ok(child) = jcode_env::command("notify-send")
@@ -815,7 +815,7 @@
             reap_notification_child(child);
         }
     }
-    #[cfg(not(any(target_os = "macos", target_os = "linux")))]
+    #[cfg(not(any(target_os = "freebsd", target_os = "macos", target_os = "linux")))]
     {
         let _ = (title, subtitle, body, sound);
     }
