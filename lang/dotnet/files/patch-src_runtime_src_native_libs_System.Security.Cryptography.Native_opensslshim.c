--- src/runtime/src/native/libs/System.Security.Cryptography.Native/opensslshim.c.orig	2026-10-29 14:29:54 UTC
+++ src/runtime/src/native/libs/System.Security.Cryptography.Native/opensslshim.c
@@ -148,6 +148,12 @@ static void OpenLibraryOnce(void)
         DlOpen(MAKELIB("30"));
     }
 
+    if (libssl == NULL)
+    {
+        // OpenSSL 3.5 from base as found in FreeBSD 15.0
+        DlOpen(MAKELIB("35"));
+    }
+
     // Fallbacks for OpenSSL 1.1.x
     if (libssl == NULL)
     {
