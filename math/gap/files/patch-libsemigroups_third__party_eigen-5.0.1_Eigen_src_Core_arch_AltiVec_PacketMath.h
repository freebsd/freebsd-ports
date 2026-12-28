--- pkg/semigroups/libsemigroups/third_party/eigen-5.0.1/Eigen/src/Core/arch/AltiVec/PacketMath.h.orig	2026-12-28 16:21:04 UTC
+++ pkg/semigroups/libsemigroups/third_party/eigen-5.0.1/Eigen/src/Core/arch/AltiVec/PacketMath.h
@@ -96,7 +96,15 @@ static Packet16uc p16uc_REVERSE8 = {15, 14, 13, 12, 11
 static Packet16uc p16uc_REVERSE16 = {14, 15, 12, 13, 10, 11, 8, 9, 6, 7, 4, 5, 2, 3, 0, 1};
 static Packet16uc p16uc_REVERSE8 = {15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
 
-#ifdef _BIG_ENDIAN
+// The byte order is taken from __BYTE_ORDER__ and not from _BIG_ENDIAN, which BSD system headers define for both
+// byte orders, as a value to compare _BYTE_ORDER with. Without __BYTE_ORDER__, assume little-endian.
+#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
+#define EIGEN_ALTIVEC_BIG_ENDIAN 1
+#else
+#define EIGEN_ALTIVEC_BIG_ENDIAN 0
+#endif
+
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet16uc p16uc_DUPLICATE32_HI = {0, 1, 2, 3, 0, 1, 2, 3, 4, 5, 6, 7, 4, 5, 6, 7};
 #endif
 static const Packet16uc p16uc_DUPLICATE16_EVEN = {0, 1, 0, 1, 4, 5, 4, 5, 8, 9, 8, 9, 12, 13, 12, 13};
@@ -107,7 +115,7 @@ static Packet16uc p16uc_MERGEO16 = {2, 3, 18, 19, 6, 7
 
 static Packet16uc p16uc_MERGEE16 = {0, 1, 16, 17, 4, 5, 20, 21, 8, 9, 24, 25, 12, 13, 28, 29};
 static Packet16uc p16uc_MERGEO16 = {2, 3, 18, 19, 6, 7, 22, 23, 10, 11, 26, 27, 14, 15, 30, 31};
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet16uc p16uc_MERGEH16 = {0, 1, 4, 5, 8, 9, 12, 13, 16, 17, 20, 21, 24, 25, 28, 29};
 #else
 static Packet16uc p16uc_MERGEL16 = {2, 3, 6, 7, 10, 11, 14, 15, 18, 19, 22, 23, 26, 27, 30, 31};
@@ -115,7 +123,7 @@ static Packet16uc p16uc_MERGEL16 = {2, 3, 6, 7, 10, 11
 
 // Handle endianness properly while loading constants
 // Define global static constants:
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet16uc p16uc_FORWARD = vec_lvsl(0, (float*)0);
 static Packet16uc p16uc_PSET32_WODD =
     vec_sld((Packet16uc)vec_splat((Packet4ui)p16uc_FORWARD, 0), (Packet16uc)vec_splat((Packet4ui)p16uc_FORWARD, 2),
@@ -134,7 +142,7 @@ static Packet16uc p16uc_HALF64_0_16 = vec_sld(vec_spla
             8);  //{ 4,5,6,7, 4,5,6,7, 12,13,14,15, 12,13,14,15 };
 static Packet16uc p16uc_HALF64_0_16 = vec_sld(vec_splat((Packet16uc)vec_abs(p4i_MINUS16), 0), (Packet16uc)p4i_ZERO,
                                               8);  //{ 0,0,0,0, 0,0,0,0, 16,16,16,16, 16,16,16,16};
-#endif  // _BIG_ENDIAN
+#endif  // EIGEN_ALTIVEC_BIG_ENDIAN
 
 static Packet16uc p16uc_PSET64_HI = (Packet16uc)vec_mergeh(
     (Packet4ui)p16uc_PSET32_WODD, (Packet4ui)p16uc_PSET32_WEVEN);  //{ 0,1,2,3, 4,5,6,7, 0,1,2,3, 4,5,6,7 };
@@ -518,7 +526,7 @@ EIGEN_ALWAYS_INLINE Packet pload_partial_common(const 
   Packet load = vec_xl_len(const_cast<__UNPACK_TYPE__(Packet)*>(from), n * size);
   if (offset) {
     Packet16uc shift = pset1<Packet16uc>(offset * 8 * size);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
     load = Packet(vec_sro(Packet16uc(load), shift));
 #else
     load = Packet(vec_slo(Packet16uc(load), shift));
@@ -642,7 +650,7 @@ EIGEN_ALWAYS_INLINE void pstore_partial_common(__UNPAC
   Packet store = from;
   if (offset) {
     Packet16uc shift = pset1<Packet16uc>(offset * 8 * size);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
     store = Packet(vec_slo(Packet16uc(store), shift));
 #else
     store = Packet(vec_sro(Packet16uc(store), shift));
@@ -1522,7 +1530,7 @@ EIGEN_ALWAYS_INLINE Packet ploadu_partial_common(const
   Packet load = vec_xl_len(const_cast<__UNPACK_TYPE__(Packet)*>(from), n * size);
   if (offset) {
     Packet16uc shift = pset1<Packet16uc>(offset * 8 * size);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
     load = Packet(vec_sro(Packet16uc(load), shift));
 #else
     load = Packet(vec_slo(Packet16uc(load), shift));
@@ -1744,7 +1752,7 @@ EIGEN_ALWAYS_INLINE void pstoreu_partial_common(__UNPA
   Packet store = from;
   if (offset) {
     Packet16uc shift = pset1<Packet16uc>(offset * 8 * size);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
     store = Packet(vec_slo(Packet16uc(store), shift));
 #else
     store = Packet(vec_sro(Packet16uc(store), shift));
@@ -1981,7 +1989,7 @@ EIGEN_ALWAYS_INLINE Packet8us pmerge(Packet4ui even, P
 }
 
 EIGEN_ALWAYS_INLINE Packet8us pmerge(Packet4ui even, Packet4ui odd) {
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return vec_perm(reinterpret_cast<Packet8us>(odd), reinterpret_cast<Packet8us>(even), p16uc_MERGEO16);
 #else
   return vec_perm(reinterpret_cast<Packet8us>(even), reinterpret_cast<Packet8us>(odd), p16uc_MERGEE16);
@@ -2063,7 +2071,7 @@ EIGEN_STRONG_INLINE Packet8bf F32ToBf16(Packet4f p4f) 
 #endif
 }
 
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 /**
  * Pack the high portion of two float Packets into one bfloat16 Packet
  *
@@ -3140,7 +3148,7 @@ static Packet2d p2d_MZERO = {numext::bit_cast<double>(
 static Packet2d p2d_MZERO = {numext::bit_cast<double>(0x8000000000000000ull),
                              numext::bit_cast<double>(0x8000000000000000ull)};
 
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet2d p2d_COUNTDOWN =
     reinterpret_cast<Packet2d>(vec_sld(reinterpret_cast<Packet4f>(p2d_ZERO), reinterpret_cast<Packet4f>(p2d_ONE), 8));
 #else
@@ -3517,7 +3525,7 @@ EIGEN_STRONG_INLINE Packet2d psignbit(const Packet2d& 
   return (Packet2d)vec_sra((Packet2l)a, vec_splats((unsigned long long)(63)));
 }
 #else
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet16uc p16uc_DUPSIGN = {0, 0, 0, 0, 0, 0, 0, 0, 8, 8, 8, 8, 8, 8, 8, 8};
 #else
 static Packet16uc p16uc_DUPSIGN = {7, 7, 7, 7, 7, 7, 7, 7, 15, 15, 15, 15, 15, 15, 15, 15};
@@ -3563,7 +3571,7 @@ EIGEN_ALWAYS_INLINE Packet4i shift_even_left(const Pac
 EIGEN_ALWAYS_INLINE Packet4i shift_even_left(const Packet4i& a) {
   static const Packet16uc perm = {0x14, 0x15, 0x16, 0x17, 0x00, 0x01, 0x02, 0x03,
                                   0x1c, 0x1d, 0x1e, 0x1f, 0x08, 0x09, 0x0a, 0x0b};
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return vec_perm(p4i_ZERO, a, perm);
 #else
   return vec_perm(a, p4i_ZERO, perm);
@@ -3575,7 +3583,7 @@ EIGEN_ALWAYS_INLINE Packet4i shift_odd_right(const Pac
 EIGEN_ALWAYS_INLINE Packet4i shift_odd_right(const Packet4i& a) {
   static const Packet16uc perm = {0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x12, 0x13,
                                   0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b};
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return vec_perm(p4i_ZERO, a, perm);
 #else
   return vec_perm(a, p4i_ZERO, perm);
