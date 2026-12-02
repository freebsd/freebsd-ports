--- externals/protobuf/upb/port/def.inc.orig	2026-11-27 05:30:00 UTC
+++ externals/protobuf/upb/port/def.inc
@@ -408,8 +408,11 @@
 /* UPB_SETJMP() / UPB_LONGJMP() */
 // Android uses a custom libc that does not implement all of posix, but it has
 // had sigsetjmp/siglongjmp forever on arm and since API 12 on x86. Apple has
-// sigsetjmp, but does not define the posix feature test macro.
-#if defined(__APPLE__) || defined(_POSIX_C_SOURCE) || defined(__ANDROID__)
+// sigsetjmp, but does not define the posix feature test macro. FreeBSD
+// keeps the plain pair: its sigjmp_buf is a pointer type that does not
+// match the jmp_buf stored by upb_ErrorHandler.
+#if (defined(__APPLE__) || defined(_POSIX_C_SOURCE) || defined(__ANDROID__)) \
+    && !defined(__FreeBSD__)
 // avoid setting/restoring signal mask, which involves costly syscalls
 #define UPB_SETJMP(buf) sigsetjmp(buf, 0)
 #define UPB_LONGJMP(buf, val) siglongjmp(buf, val)
