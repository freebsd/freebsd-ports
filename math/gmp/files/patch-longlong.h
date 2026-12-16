--- longlong.h.orig	2026-11-30 10:02:44 UTC
+++ longlong.h
@@ -1162,7 +1162,7 @@ extern UWtype __MPN(udiv_qrnnd) (UWtype *, UWtype, UWt
   do {									\
     UDItype __u = (u), __v = (v);					\
     (w0) = __u * __v;							\
-    (w1) = (unsigned __int128__) __u * __v >> 64;			\
+    (w1) = __extension__ (unsigned __int128) __u * __v >> 64;		\
   } while (0)
 #endif
 
