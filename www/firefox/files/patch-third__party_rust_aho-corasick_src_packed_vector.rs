--- third_party/rust/aho-corasick/src/packed/vector.rs.orig	2026-12-18 16:47:14 UTC
+++ third_party/rust/aho-corasick/src/packed/vector.rs
@@ -394,11 +394,11 @@ mod x86_64_ssse3 {
             self,
             mut f: impl FnMut(usize, u64) -> Option<T>,
         ) -> Option<T> {
-            let lane = _mm_extract_epi64(self, 0).to_bits();
+            let lane = _mm_cvtsi128_si64(self).to_bits();
             if let Some(t) = f(0, lane) {
                 return Some(t);
             }
-            let lane = _mm_extract_epi64(self, 1).to_bits();
+            let lane = _mm_cvtsi128_si64(_mm_srli_si128(self, 8)).to_bits();
             if let Some(t) = f(1, lane) {
                 return Some(t);
             }
