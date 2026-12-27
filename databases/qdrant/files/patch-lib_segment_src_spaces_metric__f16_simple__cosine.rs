--- lib/segment/src/spaces/metric_f16/simple_cosine.rs.orig	2026-12-21 00:00:00 UTC
+++ lib/segment/src/spaces/metric_f16/simple_cosine.rs
@@ -11,7 +11,13 @@
 use crate::spaces::metric_f16::sse::dot::sse_dot_similarity_half;
 #[cfg(target_arch = "x86_64")]
 use crate::spaces::simple::MIN_DIM_SIZE_AVX;
-use crate::spaces::simple::{CosineMetric, DotProductMetric, MIN_DIM_SIZE_SIMD, cosine_preprocess};
+#[cfg(any(
+    target_arch = "x86",
+    target_arch = "x86_64",
+    all(target_arch = "aarch64", target_feature = "neon")
+))]
+use crate::spaces::simple::MIN_DIM_SIZE_SIMD;
+use crate::spaces::simple::{CosineMetric, DotProductMetric, cosine_preprocess};
 #[cfg(target_arch = "x86_64")]
 use crate::spaces::simple_avx::*;
 #[cfg(all(target_arch = "aarch64", target_feature = "neon", not(windows)))]
