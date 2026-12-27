--- libs/Common/File.h.orig	2026-01-20 05:31:38 UTC
+++ libs/Common/File.h
@@ -13,6 +13,9 @@
 
 #include "Streams.h"
 
+#define STATS stat // for FreeBSD
+#define FSTAT fstat // for FreeBSD
+
 // Under both Windows and Unix, the stat function is used for classification
 
 // Under Gnu/Linux, the following classifications are defined
@@ -48,6 +51,9 @@
 #define X_OK 1
 #define W_OK 2
 #define R_OK 4
+
+#define STATS stat // for FreeBSD
+
 // Posix-style macros for Windows
 #ifndef STATS
 #ifdef _WIN64
