--- src/gui/VideoEncodingOptions.cpp.orig	2026-12-22 20:24:14 UTC
+++ src/gui/VideoEncodingOptions.cpp
@@ -15,6 +15,11 @@
 #include <algorithm>
 #include <charconv>
 #include <string>
+#ifdef __FreeBSD__
+#include <cmath>
+#include <cstdlib>
+#include <limits>
+#endif
 
 namespace gsr {
     static const double min_target_file_size_mib = 0.1;
@@ -35,9 +40,19 @@ namespace gsr {
     template <typename T>
     static T parse_entry_number(const Entry *entry, T default_value) {
         const std::string_view text = entry->get_text();
+#ifdef __FreeBSD__
+        // libc++ lacks floating-point std::from_chars before LLVM 20.
+        const std::string owned{text};
+        char *end = nullptr;
+        const double parsed = std::strtod(owned.c_str(), &end);
+        const bool ok = !owned.empty() && end == owned.c_str() + owned.size() && std::isfinite(parsed)
+            && parsed > 0 && parsed <= static_cast<double>(std::numeric_limits<T>::max());
+        return ok ? static_cast<T>(parsed) : default_value;
+#else
         T value = 0;
         const std::from_chars_result result = std::from_chars(text.data(), text.data() + text.size(), value);
         return result.ec == std::errc() && result.ptr == text.data() + text.size() && value > 0 ? value : default_value;
+#endif
     }
 
     static std::unique_ptr<Label> create_label(const char *text) {
