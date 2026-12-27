--- torch/csrc/profiler/kineto/libkineto/src/ThreadUtil.cpp.orig	2026-12-23 18:23:30 UTC
+++ torch/csrc/profiler/kineto/libkineto/src/ThreadUtil.cpp
@@ -134,11 +134,13 @@ constexpr size_t kMaxThreadNameLength = 16;
 namespace {
 constexpr size_t kMaxThreadNameLength = 16;
 
+#ifdef __linux__
 constexpr const char* basename(const char* s, int off = 0) {
   return !s[off]      ? s
       : s[off] == '/' ? basename(&s[off + 1])
                       : basename(s, off + 1);
 }
+#endif
 #if defined(_WIN32)
 void* getKernel32Func(const char* procName) {
   return reinterpret_cast<void*>(
