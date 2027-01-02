--- native/require-builtin/packages/native/src/native_types.cc.orig	2026-10-08 12:32:57 UTC
+++ native/require-builtin/packages/native/src/native_types.cc
@@ -69,6 +69,8 @@ std::string PlatformName() {
 std::string PlatformName() {
 #if defined(__APPLE__)
   return "darwin";
+#elif defined(__FreeBSD__)
+  return "freebsd";
 #elif defined(__linux__)
   return "linux";
 #elif defined(_WIN32)
