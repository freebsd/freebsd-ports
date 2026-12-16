--- src/zlib/inffast_chunk.c.orig	2024-01-08 00:05:10 UTC
+++ src/zlib/inffast_chunk.c
@@ -25,6 +25,8 @@
  * For conditions of distribution and use, see copyright notice in zlib.h
  */
 
+#if defined(INFLATE_CHUNK_SIMD_NEON) || defined(INFLATE_CHUNK_SIMD_SSE2)
+
 #include "zutil.h"
 #include "inftrees.h"
 #include "inflate.h"
@@ -377,3 +379,5 @@ unsigned start;         /* inflate()'s starting value 
  */
 
 #endif /* !ASMINF */
+
+#endif /* INFLATE_CHUNK_SIMD_NEON || INFLATE_CHUNK_SIMD_SSE2 */
