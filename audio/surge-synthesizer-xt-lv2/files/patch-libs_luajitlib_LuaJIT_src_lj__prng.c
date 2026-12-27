-- Work around https://github.com/LuaJIT/LuaJIT/issues/821:
-- on FreeBSD getentropy() is not weak, so the weak attribute causes
-- an undefined reference at link time.

--- libs/luajitlib/LuaJIT/src/lj_prng.c.orig	2022-03-20 05:20:02 UTC
+++ libs/luajitlib/LuaJIT/src/lj_prng.c
@@ -132,7 +132,7 @@
 #if LJ_TARGET_HAS_GETENTROPY
 extern int getentropy(void *buf, size_t len)
-#ifdef __ELF__
-  __attribute__((weak))
-#endif
+//#ifdef __ELF__
+//  __attribute__((weak))
+//#endif
 ;
 #endif
