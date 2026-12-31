-- Suppress the -Winvalid-specialization diagnostic (treated as an error by
-- default in Clang >= 21) for Sacado's std::is_same / std::is_same_v
-- specializations.  Adding the suppression globally via CXXFLAGS breaks the
-- Kokkos configure-time linker check on FreeBSD 15 / Clang 19, so suppress
-- it locally in this file only.
-- Global suppression was tried: CXXFLAGS+= -Wno-error=invalid-specialization.

--- packages/sacado/src/Kokkos_LayoutContiguous.hpp.orig	2026-12-31 00:07:56 UTC
+++ packages/sacado/src/Kokkos_LayoutContiguous.hpp
@@ -85,6 +85,10 @@ struct inner_layout< LayoutContiguous<Layout, Stride> 
 
 } // namespace Kokkos
 
+#if defined(__clang__)
+#pragma clang diagnostic push
+#pragma clang diagnostic ignored "-Winvalid-specialization"
+#endif
 // FIXME This is evil and needs refactoring urgently.
 // Make LayoutContiguous<Layout> equivalent to Layout
 namespace std {
@@ -113,6 +117,9 @@ namespace std {
   static constexpr bool is_same_v< Layout, Kokkos::LayoutContiguous<Layout,Stride>> = is_same<Kokkos::LayoutContiguous<Layout,Stride>, Layout>::value;
 #endif
 }
+#if defined(__clang__)
+#pragma clang diagnostic pop
+#endif
 
 #if KOKKOS_VERSION >= 40499
 #include "View/Kokkos_ViewMapping.hpp"
