--- third_party/blink/renderer/platform/wtf/stack_util.cc.orig	2026-12-02 00:03:03 UTC
+++ third_party/blink/renderer/platform/wtf/stack_util.cc
@@ -29,6 +29,11 @@ extern "C" void* __libc_stack_end;  // NOLINT
 #include <sanitizer/asan_interface.h>
 #endif
 
+#if BUILDFLAG(IS_BSD)
+#include <sys/signal.h>
+#include <pthread_np.h>
+#endif
+
 namespace blink {
 
 #if BUILDFLAG(IS_WIN) && defined(COMPILER_MSVC) && !defined(ADDRESS_SANITIZER)
@@ -109,6 +114,8 @@ size_t GetUnderestimatedStackSize() {
   //    low as 512k.
   //
   return 512 * 1024;
+#elif BUILDFLAG(IS_OPENBSD)
+  return 512 * 1024;
 #elif BUILDFLAG(IS_APPLE)
   // pthread_get_stacksize_np() returns too low a value for the main thread on
   // OSX 10.9,
@@ -204,6 +211,13 @@ void* GetStackStartImpl() {
   ::GetCurrentThreadStackLimits(&low_limit, &high_limit);
   return reinterpret_cast<void*>(high_limit);
 #endif
+#elif BUILDFLAG(IS_OPENBSD)
+  stack_t ss;
+  void *base;
+  int error = pthread_stackseg_np(pthread_self(), &ss);
+  CHECK(!error);
+  base = (void*)((size_t) ss.ss_sp - ss.ss_size);
+  return reinterpret_cast<uint8_t*>(base) + ss.ss_size;
 #else
 #error Unsupported getStackStart on this platform.
 #endif
