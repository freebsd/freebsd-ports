-- Enable FreeBSD file-system watching and use notify::RecommendedWatcher so the type matches whichever backend the notify crate selects.
-- upstreamed: https://github.com/zed-industries/zed/pull/68160

--- crates/fs/src/fs_watcher.rs.orig	2026-12-11 18:15:56 UTC
+++ crates/fs/src/fs_watcher.rs
@@ -220,7 +220,7 @@ impl Watcher for FsWatcher {
                 }
             }
         }
-        #[cfg(target_os = "linux")]
+        #[cfg(any(target_os = "linux", target_os = "freebsd"))]
         {
             if self.registrations.lock().contains_key(path) {
                 log::trace!("path to watch is already watched: {path:?}");
@@ -512,7 +512,7 @@ pub struct GlobalWatcher {
     #[cfg(target_os = "linux")]
     watcher: Mutex<notify::INotifyWatcher>,
     #[cfg(target_os = "freebsd")]
-    watcher: Mutex<notify::KqueueWatcher>,
+    watcher: Mutex<notify::RecommendedWatcher>,
     #[cfg(target_os = "windows")]
     watcher: Mutex<notify::ReadDirectoryChangesWatcher>,
 }
