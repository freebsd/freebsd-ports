--- prnt/hpijs/hpcupsfax.cpp.orig	2026-11-12 09:33:02 UTC
+++ prnt/hpijs/hpcupsfax.cpp
@@ -94,7 +94,7 @@ static void GetLogLevel ()
     FILE    *fp;
     char    str[258];
     char    *p;
-    fp = fopen ("/etc/cups/cupsd.conf", "r");
+    fp = fopen ("/usr/local/etc/cups/cupsd.conf", "r");
     if (fp == NULL)
         return;
     while (!feof (fp))
@@ -711,7 +711,7 @@ int main (int argc, char **argv)
          return 1;
     }
     else
-        fchmod(fileno(pFilePtrFax), S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP );
+        fchmod(fileno(pFilePtrFax), S_IRUSR | S_IWUSR | S_IRGRP );
 
     /*********** MAIN ***********/
 
