--- NeuralAmpModelerCore/Dependencies/eigen/Eigen/src/Core/arch/AltiVec/PacketMath.h.orig	2025-03-17 06:46:32 UTC
+++ NeuralAmpModelerCore/Dependencies/eigen/Eigen/src/Core/arch/AltiVec/PacketMath.h
@@ -106,7 +106,15 @@ static Packet16uc p16uc_REVERSE8 = { 15,14,13,12,11,10
 static Packet16uc p16uc_REVERSE8 = { 15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,0 };
 #endif
 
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
 static Packet16uc p16uc_DUPLICATE32_HI = { 0,1,2,3, 0,1,2,3, 4,5,6,7, 4,5,6,7 };
 #endif
 static const Packet16uc p16uc_DUPLICATE16_EVEN= { 0,1 ,0,1, 4,5, 4,5, 8,9, 8,9, 12,13, 12,13 };
@@ -116,7 +124,7 @@ static Packet16uc p16uc_MERGEO16 = { 2,3, 18,19, 6,7, 
 
 static Packet16uc p16uc_MERGEE16 = { 0,1, 16,17, 4,5, 20,21, 8,9, 24,25, 12,13, 28,29 };
 static Packet16uc p16uc_MERGEO16 = { 2,3, 18,19, 6,7, 22,23, 10,11, 26,27, 14,15, 30,31 };
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet16uc p16uc_MERGEH16 = { 0,1, 4,5, 8,9, 12,13, 16,17, 20,21, 24,25, 28,29 };
 #else
 static Packet16uc p16uc_MERGEL16 = { 2,3, 6,7, 10,11, 14,15, 18,19, 22,23, 26,27, 30,31 };
@@ -124,7 +132,7 @@ static Packet16uc p16uc_MERGEL16 = { 2,3, 6,7, 10,11, 
 
 // Handle endianness properly while loading constants
 // Define global static constants:
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet16uc p16uc_FORWARD = vec_lvsl(0, (float*)0);
 static Packet16uc p16uc_PSET32_WODD   = vec_sld((Packet16uc) vec_splat((Packet4ui)p16uc_FORWARD, 0), (Packet16uc) vec_splat((Packet4ui)p16uc_FORWARD, 2), 8);//{ 0,1,2,3, 0,1,2,3, 8,9,10,11, 8,9,10,11 };
 static Packet16uc p16uc_PSET32_WEVEN  = vec_sld(p16uc_DUPLICATE32_HI, (Packet16uc) vec_splat((Packet4ui)p16uc_FORWARD, 3), 8);//{ 4,5,6,7, 4,5,6,7, 12,13,14,15, 12,13,14,15 };
@@ -134,7 +142,7 @@ static Packet16uc p16uc_HALF64_0_16 = vec_sld(vec_spla
 static Packet16uc p16uc_PSET32_WODD = vec_sld((Packet16uc) vec_splat((Packet4ui)p16uc_FORWARD, 1), (Packet16uc) vec_splat((Packet4ui)p16uc_FORWARD, 3), 8);//{ 0,1,2,3, 0,1,2,3, 8,9,10,11, 8,9,10,11 };
 static Packet16uc p16uc_PSET32_WEVEN = vec_sld((Packet16uc) vec_splat((Packet4ui)p16uc_FORWARD, 0), (Packet16uc) vec_splat((Packet4ui)p16uc_FORWARD, 2), 8);//{ 4,5,6,7, 4,5,6,7, 12,13,14,15, 12,13,14,15 };
 static Packet16uc p16uc_HALF64_0_16 = vec_sld(vec_splat((Packet16uc) vec_abs(p4i_MINUS16), 0), (Packet16uc)p4i_ZERO, 8);      //{ 0,0,0,0, 0,0,0,0, 16,16,16,16, 16,16,16,16};
-#endif // _BIG_ENDIAN
+#endif // EIGEN_ALTIVEC_BIG_ENDIAN
 
 static Packet16uc p16uc_PSET64_HI = (Packet16uc) vec_mergeh((Packet4ui)p16uc_PSET32_WODD, (Packet4ui)p16uc_PSET32_WEVEN);     //{ 0,1,2,3, 4,5,6,7, 0,1,2,3, 4,5,6,7 };
 static Packet16uc p16uc_PSET64_LO = (Packet16uc) vec_mergel((Packet4ui)p16uc_PSET32_WODD, (Packet4ui)p16uc_PSET32_WEVEN);     //{ 8,9,10,11, 12,13,14,15, 8,9,10,11, 12,13,14,15 };
@@ -535,7 +543,7 @@ EIGEN_ALWAYS_INLINE Packet pload_partial_common(const 
   Packet load = vec_xl_len(const_cast<__UNPACK_TYPE__(Packet)*>(from), n * size);
   if (offset) {
     Packet16uc shift = pset1<Packet16uc>(offset * 8 * size);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
     load = Packet(vec_sro(Packet16uc(load), shift));
 #else
     load = Packet(vec_slo(Packet16uc(load), shift));
@@ -657,7 +665,7 @@ template<typename Packet> EIGEN_ALWAYS_INLINE void pst
   Packet store = from;
   if (offset) {
     Packet16uc shift = pset1<Packet16uc>(offset * 8 * size);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
     store = Packet(vec_slo(Packet16uc(store), shift));
 #else
     store = Packet(vec_sro(Packet16uc(store), shift));
@@ -1200,7 +1208,7 @@ template<typename Packet> EIGEN_STRONG_INLINE Packet p
 template<typename Packet> EIGEN_STRONG_INLINE Packet ploadu_common(const __UNPACK_TYPE__(Packet)* from)
 {
   EIGEN_DEBUG_ALIGNED_LOAD
-#if defined(EIGEN_VECTORIZE_VSX) || !defined(_BIG_ENDIAN)
+#if defined(EIGEN_VECTORIZE_VSX) || !EIGEN_ALTIVEC_BIG_ENDIAN
   EIGEN_DEBUG_UNALIGNED_LOAD
   return vec_xl(0, const_cast<__UNPACK_TYPE__(Packet)*>(from));
 #else
@@ -1372,7 +1380,7 @@ template<typename Packet> EIGEN_STRONG_INLINE void pst
 template<typename Packet> EIGEN_STRONG_INLINE void pstoreu_common(__UNPACK_TYPE__(Packet)*  to, const Packet& from)
 {
   EIGEN_DEBUG_UNALIGNED_STORE
-#if defined(EIGEN_VECTORIZE_VSX) || !defined(_BIG_ENDIAN)
+#if defined(EIGEN_VECTORIZE_VSX) || !EIGEN_ALTIVEC_BIG_ENDIAN
   vec_xst(from, 0, to);
 #else
   // Taken from http://developer.apple.com/hardwaredrivers/ve/alignment.html
@@ -1611,7 +1619,7 @@ EIGEN_ALWAYS_INLINE Packet8us pmerge(Packet4ui even, P
 }
 
 EIGEN_ALWAYS_INLINE Packet8us pmerge(Packet4ui even, Packet4ui odd) {
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return vec_perm(reinterpret_cast<Packet8us>(odd), reinterpret_cast<Packet8us>(even), p16uc_MERGEO16);
 #else
   return vec_perm(reinterpret_cast<Packet8us>(even), reinterpret_cast<Packet8us>(odd), p16uc_MERGEE16);
@@ -1697,7 +1705,7 @@ EIGEN_STRONG_INLINE Packet8bf F32ToBf16(Packet4f p4f){
 #endif
 }
 
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 /**
  * Pack the high portion of two float Packets into one bfloat16 Packet
  *
@@ -2001,7 +2009,7 @@ template<> EIGEN_STRONG_INLINE int predux<Packet4i>(co
 {
   Packet4i sum;
   sum = vec_sums(a, p4i_ZERO);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   sum = vec_sld(sum, p4i_ZERO, 12);
 #else
   sum = vec_sld(p4i_ZERO, sum, 4);
@@ -2814,7 +2822,7 @@ static Packet2d  p2d_MZERO = { numext::bit_cast<double
 static Packet2d  p2d_MZERO = { numext::bit_cast<double>(0x8000000000000000ull),
                                numext::bit_cast<double>(0x8000000000000000ull) };
 
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet2d p2d_COUNTDOWN = reinterpret_cast<Packet2d>(vec_sld(reinterpret_cast<Packet4f>(p2d_ZERO), reinterpret_cast<Packet4f>(p2d_ONE), 8));
 #else
 static Packet2d p2d_COUNTDOWN = reinterpret_cast<Packet2d>(vec_sld(reinterpret_cast<Packet4f>(p2d_ONE), reinterpret_cast<Packet4f>(p2d_ZERO), 8));
@@ -3070,7 +3078,7 @@ template<> EIGEN_STRONG_INLINE Packet2d psignbit(const
 #ifdef __POWER8_VECTOR__
 template<> EIGEN_STRONG_INLINE Packet2d psignbit(const Packet2d&  a) { return (Packet2d)vec_sra((Packet2l)a, vec_splats((unsigned long long)(63))); }
 #else
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet16uc p16uc_DUPSIGN = { 0,0,0,0, 0,0,0,0, 8,8,8,8, 8,8,8,8 };
 #else
 static Packet16uc p16uc_DUPSIGN = { 7,7,7,7, 7,7,7,7, 15,15,15,15, 15,15,15,15 };
@@ -3139,7 +3147,7 @@ EIGEN_ALWAYS_INLINE Packet4i shift_even_left(const Pac
   static const Packet16uc perm = {
       0x14, 0x15, 0x16, 0x17, 0x00, 0x01, 0x02, 0x03, 
       0x1c, 0x1d, 0x1e, 0x1f, 0x08, 0x09, 0x0a, 0x0b };
-  #ifdef  _BIG_ENDIAN
+  #if EIGEN_ALTIVEC_BIG_ENDIAN
     return vec_perm(p4i_ZERO, a, perm);
   #else
     return vec_perm(a, p4i_ZERO, perm);
@@ -3152,7 +3160,7 @@ EIGEN_ALWAYS_INLINE Packet4i shift_odd_right(const Pac
   static const Packet16uc perm = {
       0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x12, 0x13, 
       0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b };
-  #ifdef  _BIG_ENDIAN
+  #if EIGEN_ALTIVEC_BIG_ENDIAN
     return vec_perm(p4i_ZERO, a, perm);
   #else
     return vec_perm(a, p4i_ZERO, perm);
