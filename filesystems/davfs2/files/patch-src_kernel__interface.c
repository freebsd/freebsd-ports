--- src/kernel_interface.c.orig	2024-11-20 10:17:28 UTC
+++ src/kernel_interface.c
@@ -118,7 +118,7 @@ add_iovec_opt(struct iovec **iov, int *iovlen, const c
 static void free_iovec (struct iovec *iov, int iovlen)
 {
     int i = 0;
-    for (i = 0; i <= iovlen;  i+=2)
+    for (i = 0; i < iovlen; i+=2)
     {
         if (iov[i].iov_base)
             free(iov[i].iov_base);
