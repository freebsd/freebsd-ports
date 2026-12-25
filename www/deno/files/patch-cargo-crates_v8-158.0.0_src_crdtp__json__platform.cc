--- cargo-crates/v8-158.0.0/src/crdtp_json_platform.cc.orig	2026-12-26 05:56:43 UTC
+++ cargo-crates/v8-158.0.0/src/crdtp_json_platform.cc
@@ -0,0 +1,66 @@
+// Copyright 2018-2026 the Deno authors. MIT license.
+//
+// For building against the public API of the V8 of lang/v8 on FreeBSD: the
+// number conversions of crdtp's JSON, which V8's json_platform_v8.cc does with
+// internal functions of V8, done the same way with those of C++ and libc.
+
+#include <xlocale.h>
+
+#include <charconv>
+#include <cmath>
+#include <cstdlib>
+#include <string>
+
+#include "v8/third_party/inspector_protocol/crdtp/json_platform.h"
+
+namespace v8_crdtp {
+namespace json {
+namespace platform {
+
+// Parses |str| into |result|. Returns false iff there are
+// leftover characters or parsing errors.
+bool StrToD(const char* str, double* result) {
+  static const locale_t c_locale = newlocale(LC_ALL_MASK, "C", nullptr);
+  char* end;
+  *result = strtod_l(str, &end, c_locale);
+  return end != str && *end == '\0' && std::isfinite(*result);
+}
+
+// Prints |value| in a format suitable for JSON, as Number.prototype.toString
+// does: the shortest digits that read back as |value|.
+std::string DToStr(double value) {
+  if (std::isnan(value)) return "NaN";
+  if (std::isinf(value)) return value < 0 ? "-Infinity" : "Infinity";
+  if (value == 0) return "0";
+  char buffer[32];
+  auto [ptr, ec] = std::to_chars(buffer, buffer + sizeof(buffer),
+                                 std::fabs(value),
+                                 std::chars_format::scientific);
+  std::string scientific(buffer, ptr);  // d[.ddd]e[+-]xx
+  size_t e = scientific.find('e');
+  std::string digits = scientific.substr(0, 1);
+  if (e > 1) digits += scientific.substr(2, e - 2);
+  int k = static_cast<int>(digits.size());
+  int n = std::atoi(scientific.c_str() + e + 1) + 1;
+  std::string out = value < 0 ? "-" : "";
+  if (k <= n && n <= 21) {
+    out += digits;
+    out.append(n - k, '0');
+  } else if (0 < n && n <= 21) {
+    out += digits.substr(0, n) + "." + digits.substr(n);
+  } else if (-6 < n && n <= 0) {
+    out += "0.";
+    out.append(-n, '0');
+    out += digits;
+  } else {
+    out += digits.substr(0, 1);
+    if (k > 1) out += "." + digits.substr(1);
+    out += n - 1 < 0 ? "e-" : "e+";
+    out += std::to_string(std::abs(n - 1));
+  }
+  return out;
+}
+
+}  // namespace platform
+}  // namespace json
+}  // namespace v8_crdtp
