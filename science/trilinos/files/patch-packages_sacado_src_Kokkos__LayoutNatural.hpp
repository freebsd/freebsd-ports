-- Suppress the -Winvalid-specialization diagnostic (treated as an error by
-- default in Clang >= 21) for Sacado's std::is_same specializations.
-- Adding the suppression globally via CXXFLAGS breaks the Kokkos configure-time
-- linker check on FreeBSD 15 / Clang 19, so suppress it locally in this file only.
-- Global suppression was tried: CXXFLAGS+= -Wno-error=invalid-specialization.

--- packages/sacado/src/Kokkos_LayoutNatural.hpp.orig	2026-12-31 00:07:56 UTC
+++ packages/sacado/src/Kokkos_LayoutNatural.hpp
@@ -64,6 +64,10 @@ struct inner_layout< LayoutNatural<Layout> > {
 
 } // namespace Kokkos
 
+#if defined(__clang__)
+#pragma clang diagnostic push
+#pragma clang diagnostic ignored "-Winvalid-specialization"
+#endif
 // Make LayoutNatural<Layout> equivalent to Layout
 namespace std {
 
@@ -78,6 +82,9 @@ namespace std {
   };
 
 }
+#if defined(__clang__)
+#pragma clang diagnostic pop
+#endif
 
 #if KOKKOS_VERSION >= 40499
 #include "View/Kokkos_ViewMapping.hpp"
