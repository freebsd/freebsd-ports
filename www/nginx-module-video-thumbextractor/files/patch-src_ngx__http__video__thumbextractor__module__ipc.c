--- src/ngx_http_video_thumbextractor_module_ipc.c.orig	2023-01-29 20:32:39 UTC
+++ src/ngx_http_video_thumbextractor_module_ipc.c
@@ -171,6 +171,35 @@ ngx_http_video_thumbextractor_fork_extract_process(ngx
 }
 
 
+#if (NGX_HAVE_KQUEUE)
+extern int  ngx_kqueue;
+#endif
+
+
+/*
+ * fork() does not hand the kernel event queue on to the child, so the
+ * close() in ngx_kqueue_done() fails with EBADF, and the child writes an
+ * alert into the error log for every single thumbnail.  Put a queue of
+ * the child's own in its place, which ngx_kqueue_done() can close.
+ */
+static void
+ngx_http_video_thumbextractor_done_events(void)
+{
+#if (NGX_HAVE_KQUEUE)
+    if (ngx_event_flags & NGX_USE_KQUEUE_EVENT) {
+        ngx_kqueue = kqueue();
+
+        if (ngx_kqueue == -1) {
+            ngx_log_error(NGX_LOG_ALERT, ngx_cycle->log, ngx_errno,
+                          "video thumb extractor module: kqueue() failed");
+        }
+    }
+#endif
+
+    ngx_done_events((ngx_cycle_t *) ngx_cycle);
+}
+
+
 void
 ngx_http_video_thumbextractor_run_extract(ngx_http_video_thumbextractor_ipc_t *ipc_ctx)
 {
@@ -186,7 +215,7 @@ ngx_http_video_thumbextractor_run_extract(ngx_http_vid
     ngx_pool_t                                *pool;
     ngx_int_t                                  i;
 
-    ngx_done_events((ngx_cycle_t *) ngx_cycle);
+    ngx_http_video_thumbextractor_done_events();
 
     if (signal(SIGTERM, ngx_http_video_thumbextractor_sig_handler) == SIG_ERR) {
         ngx_log_error(NGX_LOG_ERR, ngx_cycle->log, ngx_errno, "video thumb extractor module: could not set the catch signal for SIGTERM");
@@ -499,7 +528,7 @@ ngx_http_video_thumbextractor_cleanup_extract_process(
         ngx_destroy_pool(transfer->pool);
     }
 
-    ngx_done_events((ngx_cycle_t *) ngx_cycle);
+    ngx_http_video_thumbextractor_done_events();
 }
 
 
