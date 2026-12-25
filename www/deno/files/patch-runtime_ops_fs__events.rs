--- runtime/ops/fs_events.rs	2026-12-09 19:46:26 UTC
+++ runtime/ops/fs_events.rs
@@ -565,6 +565,17 @@ fn op_fs_events_open(
     let mut watched_paths = inner.watched_paths.lock();
     let mut watcher = inner.watcher.lock();
     for path in &resolved_paths {
+      // The kqueue backend of notify turns the error of a missing path into
+      // a Generic one, losing the NotFound class that inotify reports.
+      #[cfg(target_os = "freebsd")]
+      if let Err(e) = std::fs::metadata(path) {
+        drop(watcher);
+        drop(watched_paths);
+        rollback_partial_open(&inner, id, &watched);
+        return Err(FsEventsError::Notify(JsNotifyError(
+          NotifyError::io(e).add_path(path.clone()),
+        )));
+      }
       let key = (path.clone(), recursive_mode);
       let count = watched_paths.entry(key.clone()).or_insert(0);
       if *count == 0
