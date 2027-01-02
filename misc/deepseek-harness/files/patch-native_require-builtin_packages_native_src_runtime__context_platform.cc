--- native/require-builtin/packages/native/src/runtime_context/platform.cc.orig	2026-10-08 12:32:57 UTC
+++ native/require-builtin/packages/native/src/runtime_context/platform.cc
@@ -28,9 +28,9 @@ Result<CurrentContextRead> ReadCurrentV8Context(
   return ReadDarwinArm64CurrentV8Context(isolate, symbols);
 #elif defined(__APPLE__) && defined(__x86_64__)
   return ReadDarwinX64CurrentV8Context(isolate, symbols);
-#elif defined(__linux__) && defined(__aarch64__)
+#elif (defined(__linux__) || defined(__FreeBSD__)) && defined(__aarch64__)
   return ReadLinuxArm64CurrentV8Context(isolate, symbols);
-#elif defined(__linux__) && defined(__x86_64__)
+#elif (defined(__linux__) || defined(__FreeBSD__)) && defined(__x86_64__)
   return ReadLinuxX64CurrentV8Context(isolate, symbols);
 #elif defined(__linux__)
   return UnsupportedContextReader("unsupported linux architecture current-context reader");
