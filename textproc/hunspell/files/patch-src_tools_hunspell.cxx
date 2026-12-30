--- src/tools/hunspell.cxx.orig	2026-10-26 16:29:20 UTC
+++ src/tools/hunspell.cxx
@@ -115,14 +115,12 @@
   HUNSPELL_DATADIR "/hunspell:"        \
   HUNSPELL_DATADIR "/myspell:"         \
   HUNSPELL_DATADIR "/myspell/dicts:"   \
-  "/usr/share/hunspell:"      \
-  "/usr/share/myspell:"       \
-  "/usr/share/myspell/dicts"
+  "%%PREFIX%%/share/hunspell:"      \
+  "%%PREFIX%%/share/myspell:"       \
+  "%%PREFIX%%/share/myspell/dicts"
 #define HOME getenv("HOME")
 #define LODIR                                       \
-  "/opt/libreoffice/share/extensions:"              \
-  "/usr/lib/libreoffice/share/extensions:"          \
-  "/usr/lib64/libreoffice/share/extensions"
+  "%%PREFIX%%/lib/libreoffice/share/extensions:"
 #define DICBASENAME ".hunspell_"
 #define LOGFILE "/tmp/hunspell.log"
 #define DIRSEPCH '/'
