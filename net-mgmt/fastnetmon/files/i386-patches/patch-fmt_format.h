--- fmt/format.h.orig	2026-12-15 13:26:26 UTC
+++ fmt/format.h
@@ -3105,7 +3105,7 @@ FMT_CONSTEXPR20 void format_hexfloat(Float value, form
     if (v >= 8) {
       const auto inc = carrier_uint(1) << (shift + 4);
       f.f += inc;
-      f.f &= ~(inc - 1);
+      f.f &= ~(static_cast<unsigned long long>(inc) - 1ULL);
     }
 
     // Check long double overflow
