--- native/require-builtin/packages/native/src/runtime_probe/platform.cc.orig	2026-10-08 12:32:57 UTC
+++ native/require-builtin/packages/native/src/runtime_probe/platform.cc
@@ -8,9 +8,9 @@ Result<GetterPattern> ParseBuiltinModuleRequireGetterO
   return ParseDarwinArm64BuiltinModuleRequireGetterOffset(getter);
 #elif defined(__APPLE__) && defined(__x86_64__)
   return ParseDarwinX64BuiltinModuleRequireGetterOffset(getter);
-#elif defined(__linux__) && defined(__aarch64__)
+#elif (defined(__linux__) || defined(__FreeBSD__)) && defined(__aarch64__)
   return ParseLinuxArm64BuiltinModuleRequireGetterOffset(getter);
-#elif defined(__linux__) && defined(__x86_64__)
+#elif (defined(__linux__) || defined(__FreeBSD__)) && defined(__x86_64__)
   return ParseLinuxX64BuiltinModuleRequireGetterOffset(getter);
 #elif defined(__linux__)
   return Result<GetterPattern>::Failure(Status::Failure(
