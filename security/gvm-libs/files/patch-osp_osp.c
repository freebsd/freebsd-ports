--- osp/osp.c.orig	2026-12-15 04:54:31.000000000 -0800
+++ osp/osp.c	2026-12-20 12:09:06.476061000 -0800
@@ -134,7 +134,9 @@
   if (host && *host == '/')
     {
       struct sockaddr_un addr;
+#if !defined(__FreeBSD__)
       int len;
+#endif
 
       if (strlen (host) >= sizeof (addr.sun_path))
         {
@@ -152,9 +154,13 @@
         }
 
       addr.sun_family = AF_UNIX;
+#if defined (__FreeBSD__)
+      strcpy (addr.sun_path, host);
+#else
       memset (addr.sun_path, 0, sizeof (addr.sun_path));
       memcpy (addr.sun_path, host, strlen (host));
       len = strlen (addr.sun_path) + sizeof (addr.sun_family);
+#endif
 
       /* Set timeout */
       struct timeval tv;
@@ -165,7 +171,11 @@
       setsockopt (connection->socket, SOL_SOCKET, SO_SNDTIMEO, &tv,
                   sizeof (struct timeval));
 
+#if defined (__FreeBSD__)
+      if (connect (connection->socket, (struct sockaddr *) &addr, sizeof(struct sockaddr_un)) == -1)
+#else
       if (connect (connection->socket, (struct sockaddr *) &addr, len) == -1)
+#endif
         {
           close (connection->socket);
           g_free (connection);
