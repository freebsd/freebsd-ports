-- Replace std::from_chars for floating point with std::stod because older
-- libc++ versions (e.g. FreeBSD 15.1's) do not implement the floating-point
-- overload of std::from_chars.

--- subprojects/zecalculator/include/zecalculator/parsing/impl/parser.h.orig	2026-12-21 08:49:52 UTC
+++ subprojects/zecalculator/include/zecalculator/parsing/impl/parser.h
@@ -34,7 +34,7 @@
 #include <array>
 #include <cmath>
 #include <optional>
-#include <charconv>
+#include <string>
 #include <string_view>
 #include <utility>
 #include <stack>
@@ -44,12 +44,22 @@ inline std::optional<std::pair<double, size_t>> to_dou
 
 inline std::optional<std::pair<double, size_t>> to_double(std::string_view view)
 {
-  double value = std::nan("");
-  std::from_chars_result result = std::from_chars(view.begin(), view.end(), value);
-
-  if (result.ec == std::errc()) [[likely]]
-    return std::make_pair(value, size_t(result.ptr - view.begin()));
-  else return {};
+  // std::from_chars for floating point is not available in older libc++ versions,
+  // use std::stod as a portable fallback.
+  try
+  {
+    size_t idx = 0;
+    double value = std::stod(std::string(view), &idx);
+    return std::make_pair(value, idx);
+  }
+  catch (const std::invalid_argument&)
+  {
+    return {};
+  }
+  catch (const std::out_of_range&)
+  {
+    return {};
+  }
 }
 
 inline std::expected<std::vector<Token>, Error> tokenize(std::string_view expression)
