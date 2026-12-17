--- tools/gsr-ui-cli/main.c.orig	2026-12-11 11:14:15 UTC
+++ tools/gsr-ui-cli/main.c
@@ -28,6 +28,16 @@ static bool build_abstract_address(const char *name, s
     const int path_len = snprintf(path, sizeof(path), "%s/%s", dir, name);
     if(path_len <= 0)
         return false;
+#ifdef __FreeBSD__
+    // No abstract sockets on FreeBSD, bind a real socket file.
+    if((size_t)path_len + 1 > sizeof(addr->sun_path))
+        return false;
+
+    memset(addr, 0, sizeof(*addr));
+    addr->sun_family = AF_UNIX;
+    memcpy(addr->sun_path, path, (size_t)path_len + 1);
+    *addrlen_out = (socklen_t)(offsetof(struct sockaddr_un, sun_path) + path_len + 1);
+#else
     /* Need room for the leading NUL byte plus path_len bytes of name. */
     if((size_t)path_len + 1 > sizeof(addr->sun_path))
         return false;
@@ -37,6 +47,7 @@ static bool build_abstract_address(const char *name, s
     addr->sun_path[0] = '\0';
     memcpy(addr->sun_path + 1, path, (size_t)path_len);
     *addrlen_out = (socklen_t)(offsetof(struct sockaddr_un, sun_path) + 1 + (size_t)path_len);
+#endif
     return true;
 }
 
