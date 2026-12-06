--- src/runtime/src/native/libs/System.Security.Cryptography.Native/opensslshim.c.orig	2026-10-29 14:29:54 UTC
+++ src/runtime/src/native/libs/System.Security.Cryptography.Native/opensslshim.c
@@ -135,17 +135,23 @@ static void OpenLibraryOnce(void)
     }
 
 #ifdef __FreeBSD__
-    // The ports version of OpenSSL is used over base where possible
     if (libssl == NULL)
     {
-        // OpenSSL 3.0 from ports
-        DlOpen(MAKELIB("12"));
+        // OpenSSL 3.5 from base as found in FreeBSD 15.0
+        DlOpen(MAKELIB("35"));
     }
 
     if (libssl == NULL)
     {
         // OpenSSL 3.0 from base as found in FreeBSD 14.0
         DlOpen(MAKELIB("30"));
+    }
+
+    // The ports version of OpenSSL is used over base where possible
+    if (libssl == NULL)
+    {
+        // OpenSSL 3.0 from ports
+        DlOpen(MAKELIB("12"));
     }
 
     // Fallbacks for OpenSSL 1.1.x
