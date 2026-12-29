--- src/lj_prng.c.orig	2026-01-09 17:46:32 UTC
+++ src/lj_prng.c
@@ -113,6 +113,11 @@ static PRGR libfunc_rgr;
 #include <sys/syscall.h>
 #else
 
+/* Respect a pre-existing LJ_TARGET_HAS_GETENTROPY definition (e.g. from
+** the build system), but keep every probe below reachable: guard each
+** probe with its own #ifndef so a negative probe (e.g. macOS without a
+** recent enough deployment target) does not skip the remaining ones. */
+#ifndef LJ_TARGET_HAS_GETENTROPY
 #if LJ_TARGET_OSX && !LJ_TARGET_IOS
 /*
 ** In their infinite wisdom Apple decided to disallow getentropy() in the
@@ -125,9 +130,13 @@ static PRGR libfunc_rgr;
 #if __MAC_OS_X_VERSION_MIN_REQUIRED >= 101200
 #define LJ_TARGET_HAS_GETENTROPY	1
 #endif
-#elif (LJ_TARGET_BSD && !defined(__NetBSD__)) || LJ_TARGET_SOLARIS || LJ_TARGET_CYGWIN || LJ_TARGET_QNX || LJ_TARGET_HURD
+#endif
+#endif
+#ifndef LJ_TARGET_HAS_GETENTROPY
+#if (LJ_TARGET_BSD && !defined(__NetBSD__)) || LJ_TARGET_SOLARIS || LJ_TARGET_CYGWIN || LJ_TARGET_QNX || LJ_TARGET_HURD
 #define LJ_TARGET_HAS_GETENTROPY	1
 #endif
+#endif

 #if LJ_TARGET_HAS_GETENTROPY
 extern int getentropy(void *buf, size_t len)
