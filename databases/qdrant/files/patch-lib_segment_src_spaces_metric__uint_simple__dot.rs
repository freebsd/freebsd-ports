--- lib/segment/src/spaces/metric_uint/simple_dot.rs.orig	2026-12-21 00:00:00 UTC
+++ lib/segment/src/spaces/metric_uint/simple_dot.rs
@@ -9,9 +9,15 @@
 use crate::spaces::metric_uint::neon::dot::neon_dot_similarity_bytes;
 #[cfg(any(target_arch = "x86", target_arch = "x86_64"))]
 use crate::spaces::metric_uint::sse2::dot::sse_dot_similarity_bytes;
+use crate::spaces::simple::DotProductMetric;
 #[cfg(target_arch = "x86_64")]
 use crate::spaces::simple::MIN_DIM_SIZE_AVX;
-use crate::spaces::simple::{DotProductMetric, MIN_DIM_SIZE_SIMD};
+#[cfg(any(
+    target_arch = "x86",
+    target_arch = "x86_64",
+    all(target_arch = "aarch64", target_feature = "neon")
+))]
+use crate::spaces::simple::MIN_DIM_SIZE_SIMD;
 use crate::types::Distance;
 
 impl Metric<VectorElementTypeByte> for DotProductMetric {
