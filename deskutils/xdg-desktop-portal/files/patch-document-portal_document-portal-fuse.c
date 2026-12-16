--- document-portal/document-portal-fuse.c.orig	2026-06-17 16:46:28 UTC
+++ document-portal/document-portal-fuse.c
@@ -3430,9 +3430,6 @@ xdp_fuse_init_cb (void                  *userdata,
 
   g_debug ("INIT");
 
-  /* atomic_o_trunc: We handle O_TRUNC in create() */
-  conn->want |= FUSE_CAP_ATOMIC_O_TRUNC;
-
   if (fuse_opts->use_splice)
     {
       /* splice_read: use splice() to read from fuse pipe */
