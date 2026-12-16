-- libc++ does not implement std::from_chars for floating-point types, so the
-- PosePreprocess parser fails to compile on FreeBSD.  Replace the call with a
-- small std::strtof-based helper that reports how many characters were
-- consumed, preserving the original validation semantics.

--- src/addons/score-addon-onnx/OnnxModels/PosePreprocess.hpp.orig	2026-12-15 13:59:56.136995000 -0800
+++ src/addons/score-addon-onnx/OnnxModels/PosePreprocess.hpp	2026-12-15 14:00:10.199852000 -0800
@@ -4,9 +4,10 @@

 #include <algorithm>
 #include <array>
-#include <charconv>
+#include <cstdlib>
 #include <cmath>
 #include <optional>
+#include <string>
 #include <string_view>

 namespace OnnxModels
@@ -48,6 +49,16 @@
   return normMeanStd(layout, {-b * s, -b * s, -b * s}, {s, s, s});
 }

+// libc++ does not implement std::from_chars for floating-point types.
+inline bool parse_float(std::string_view text, float& value, std::size_t& consumed) noexcept
+{
+  std::string tmp{text};
+  char* end{};
+  value = std::strtof(tmp.c_str(), &end);
+  consumed = static_cast<std::size_t>(end - tmp.c_str());
+  return consumed != 0;
+}
+
 // Parse the two triples in tensor channel order and in byte units. Reject a
 // partial edit as a whole; never send zero divisors or infinities to inference.
 inline std::optional<NormSpec> customNorm(
@@ -60,10 +71,10 @@
     if(start == text.npos)
       return {};
     text.remove_prefix(start);
-    const auto [end, err] = std::from_chars(text.data(), text.data() + text.size(), x);
-    if(err != std::errc{} || ossia::safe_isnan(x) || ossia::safe_isinf(x))
+    std::size_t consumed{};
+    if(!parse_float(text, x, consumed) || ossia::safe_isnan(x) || ossia::safe_isinf(x))
       return {};
-    text.remove_prefix(end - text.data());
+    text.remove_prefix(consumed);
     if(!text.empty() && text.front() != ' ')
       return {};
   }
