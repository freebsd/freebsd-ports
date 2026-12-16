--- src/lodepng/lodepng.cpp.orig	2024-01-08 00:05:10 UTC
+++ src/lodepng/lodepng.cpp
@@ -3375,7 +3375,7 @@ static void sig_handler(int signo) {
   }
 }
 
-static char windowbits(unsigned long len) {
+static int windowbits(unsigned long len) {
   int result = 0;
 #ifdef __GNUC__
   result = __builtin_clzl(len) ^ (8 * sizeof(unsigned long) - 1);
