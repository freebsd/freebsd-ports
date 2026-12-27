--- torch/csrc/profiler/kineto/libkineto/src/Logger.h.orig	2026-12-23 18:26:00 UTC
+++ torch/csrc/profiler/kineto/libkineto/src/Logger.h
@@ -154,7 +154,7 @@ class Logger {
  private:
   std::stringstream buf_;
   std::ostream& out_;
-  int errnum_;
+  [[maybe_unused]] int errnum_;
   int messageSeverity_;
   static std::atomic_int severityLevel_;
   static std::atomic_int verboseLogLevel_;
