--- crates/remote/src/remote_client.rs.orig	2026-12-16 15:10:32 UTC
+++ crates/remote/src/remote_client.rs
@@ -59,6 +59,7 @@ pub enum RemoteOs {
     Linux,
     MacOs,
     Windows,
+    FreeBSD,
 }
 
 impl RemoteOs {
@@ -67,6 +68,7 @@ impl RemoteOs {
             RemoteOs::Linux => "linux",
             RemoteOs::MacOs => "macos",
             RemoteOs::Windows => "windows",
+            RemoteOs::FreeBSD => "freebsd",
         }
     }
 
@@ -81,6 +83,7 @@ impl RemoteOs {
             RemoteOs::Linux => "Linux",
             RemoteOs::MacOs => "macOS",
             RemoteOs::Windows => "Windows",
+            RemoteOs::FreeBSD => "FreeBSD",
         }
     }
 }
