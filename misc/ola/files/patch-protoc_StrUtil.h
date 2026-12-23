--- protoc/StrUtil.h.orig	2026-12-23 06:51:48 UTC
+++ protoc/StrUtil.h
@@ -35,9 +35,58 @@
 
 #include <google/protobuf/stubs/common.h>
 #include <stdlib.h>
+#include <iostream>
 #include <stdint.h>
 #include <string>
 #include <vector>
+
+// Compatibility definitions for protobuf internal macros removed in newer
+// versions of protobuf (29.x and later).
+#ifndef GOOGLE_LOG
+namespace ola {
+namespace logging {
+class NullStreambuf : public std::streambuf {
+ protected:
+  int overflow(int c) override { return c; }
+};
+
+class NullLogStream : public std::ostream {
+ public:
+  NullLogStream() : std::ostream(&buf_) {}
+ private:
+  NullStreambuf buf_;
+};
+
+class LogMessage {
+ public:
+  LogMessage(const char*, int, bool enabled, bool fatal)
+      : enabled_(enabled), fatal_(fatal) {}
+  ~LogMessage() {
+    if (enabled_ && fatal_) {
+      std::cerr << std::endl;
+      std::abort();
+    }
+  }
+  std::ostream& stream() { return enabled_ ? std::cerr : null_stream_; }
+ private:
+  bool enabled_;
+  bool fatal_;
+  NullLogStream null_stream_;
+};
+}  // namespace logging
+}  // namespace ola
+
+#define GOOGLE_LOG(level) \
+    ola::logging::LogMessage(__FILE__, __LINE__, true, true).stream()
+#define GOOGLE_LOG_IF(level, cond) \
+    ola::logging::LogMessage(__FILE__, __LINE__, (cond), true).stream()
+#define GOOGLE_CHECK(cond) \
+    GOOGLE_LOG_IF(FATAL, !(cond)) << "CHECK failed: " #cond ": "
+#define GOOGLE_DCHECK_EQ(a, b) \
+    GOOGLE_LOG_IF(FATAL, !((a) == (b))) << "DCHECK_EQ failed: " #a " == " #b ": "
+#define GOOGLE_DCHECK_LT(a, b) \
+    GOOGLE_LOG_IF(FATAL, !((a) < (b))) << "DCHECK_LT failed: " #a " < " #b ": "
+#endif  // GOOGLE_LOG
 
 namespace ola {
 
