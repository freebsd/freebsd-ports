--- mullvad-version/build.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-version/build.rs
@@ -25,7 +25,7 @@ impl Target {
             .as_str()
         {
             "android" => Ok(Self::Android),
-            "linux" | "windows" | "macos" => Ok(Self::Desktop),
+            "linux" | "windows" | "macos" | "freebsd" => Ok(Self::Desktop),
             other => Err(other.to_owned()),
         }
     }
