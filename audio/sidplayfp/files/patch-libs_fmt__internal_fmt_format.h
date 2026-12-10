Fix build on 32-bit platforms, which lack native 128-bit integers.

Obtained from:	https://github.com/fmtlib/fmt/commit/588b3a0f8f6a8bcf2a959cae882d5b2703e86737

--- libs/fmt_internal/fmt/format.h.orig	2026-12-10 00:00:00 UTC
+++ libs/fmt_internal/fmt/format.h
@@ -327,6 +327,9 @@
       -> uint128 {
     return {lhs.hi_ & rhs.hi_, lhs.lo_ & rhs.lo_};
   }
+  friend constexpr auto operator~(const uint128& n) -> uint128 {
+    return {~n.hi_, ~n.lo_};
+  }
   friend FMT_CONSTEXPR auto operator+(const uint128& lhs, const uint128& rhs)
       -> uint128 {
     auto result = uint128(lhs);
