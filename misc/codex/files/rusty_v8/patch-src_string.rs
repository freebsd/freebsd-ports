--- src/string.rs.orig	1970-01-01 00:00:00 UTC
+++ src/string.rs
@@ -555,6 +555,9 @@
       if r.is_ok() {
         // SAFETY: simdutf wrote `r.count` valid UTF-16 code units.
         unsafe { utf16.set_len(r.count) };
+        // simdutf wrote little-endian code units, V8 wants host byte order.
+        #[cfg(target_endian = "big")]
+        utf16.iter_mut().for_each(|u| *u = u16::from_le(*u));
         return Self::new_from_two_byte(scope, &utf16, new_type);
       }
       // Invalid UTF-8: fall through to V8's lossy `NewFromUtf8`.
@@ -1358,8 +1361,13 @@
 /// The minimum number of UTF-16 code units before we try the SIMD path.
 /// With the single-pass `convert_utf16le_to_utf8_with_errors` conversion the
 /// crossover against the scalar `decode_utf16` loop is low; measured wins start
-/// around 16 units.
-const WTF16_SIMD_THRESHOLD: usize = 16;
+/// around 16 units. simdutf reads the units as little-endian, but V8's
+/// two-byte strings are in host byte order, so big-endian hosts never take it.
+const WTF16_SIMD_THRESHOLD: usize = if cfg!(target_endian = "little") {
+  16
+} else {
+  usize::MAX
+};
 
 /// Minimum one-byte string length before the simdutf `utf8_length_from_latin1`
 /// path beats std's inline `is_ascii` SWAR scan (the simdutf FFI call has fixed
