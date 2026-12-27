FreeBSD rejects SO_SNDBUF=0 with EINVAL. Use the existing
send-buffer workaround for FreeBSD as on Apple platforms.

--- server/sock.c.orig	2026-12-22 00:00:00 UTC
+++ server/sock.c
@@ -3429,7 +3429,7 @@
         }
         sndbuf = *(DWORD *)get_req_data();
 
-#ifdef __APPLE__
+#if defined(__APPLE__) || defined(__FreeBSD__)
         if (!sndbuf)
         {
             /* setsockopt fails if a zero value is passed */
