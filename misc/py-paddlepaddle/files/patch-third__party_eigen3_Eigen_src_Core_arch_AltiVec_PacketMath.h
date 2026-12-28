--- third_party/eigen3/Eigen/src/Core/arch/AltiVec/PacketMath.h.orig	2021-03-15 20:32:24 UTC
+++ third_party/eigen3/Eigen/src/Core/arch/AltiVec/PacketMath.h
@@ -114,9 +114,17 @@ static Packet16uc p16uc_QUADRUPLICATE16_HI = { 0,1,0,1
 
 static Packet16uc p16uc_QUADRUPLICATE16_HI = { 0,1,0,1,0,1,0,1, 2,3,2,3,2,3,2,3 };
 
+// The byte order is taken from __BYTE_ORDER__ and not from _BIG_ENDIAN, which BSD system headers define for both
+// byte orders, as a value to compare _BYTE_ORDER with. Without __BYTE_ORDER__, assume little-endian.
+#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
+#define EIGEN_ALTIVEC_BIG_ENDIAN 1
+#else
+#define EIGEN_ALTIVEC_BIG_ENDIAN 0
+#endif
+
 // Handle endianness properly while loading constants
 // Define global static constants:
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet16uc p16uc_FORWARD = vec_lvsl(0, (float*)0);
 #ifdef __VSX__
 static Packet16uc p16uc_REVERSE64 = { 8,9,10,11, 12,13,14,15, 0,1,2,3, 4,5,6,7 };
@@ -130,7 +138,7 @@ static Packet16uc p16uc_HALF64_0_16 = vec_sld(vec_spla
 static Packet16uc p16uc_PSET32_WODD = vec_sld((Packet16uc) vec_splat((Packet4ui)p16uc_FORWARD, 1), (Packet16uc) vec_splat((Packet4ui)p16uc_FORWARD, 3), 8);//{ 0,1,2,3, 0,1,2,3, 8,9,10,11, 8,9,10,11 };
 static Packet16uc p16uc_PSET32_WEVEN = vec_sld((Packet16uc) vec_splat((Packet4ui)p16uc_FORWARD, 0), (Packet16uc) vec_splat((Packet4ui)p16uc_FORWARD, 2), 8);//{ 4,5,6,7, 4,5,6,7, 12,13,14,15, 12,13,14,15 };
 static Packet16uc p16uc_HALF64_0_16 = vec_sld(vec_splat((Packet16uc) vec_abs(p4i_MINUS16), 0), (Packet16uc)p4i_ZERO, 8);      //{ 0,0,0,0, 0,0,0,0, 16,16,16,16, 16,16,16,16};
-#endif // _BIG_ENDIAN
+#endif // EIGEN_ALTIVEC_BIG_ENDIAN
 
 static Packet16uc p16uc_PSET64_HI = (Packet16uc) vec_mergeh((Packet4ui)p16uc_PSET32_WODD, (Packet4ui)p16uc_PSET32_WEVEN);     //{ 0,1,2,3, 4,5,6,7, 0,1,2,3, 4,5,6,7 };
 static Packet16uc p16uc_PSET64_LO = (Packet16uc) vec_mergel((Packet4ui)p16uc_PSET32_WODD, (Packet4ui)p16uc_PSET32_WEVEN);     //{ 8,9,10,11, 12,13,14,15, 8,9,10,11, 12,13,14,15 };
@@ -139,11 +147,11 @@ static Packet16uc p16uc_COMPLEX32_REV = vec_sld(p16uc_
 
 static Packet16uc p16uc_COMPLEX32_REV = vec_sld(p16uc_REVERSE32, p16uc_REVERSE32, 8);                                         //{ 4,5,6,7, 0,1,2,3, 12,13,14,15, 8,9,10,11 };
 
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet16uc p16uc_COMPLEX32_REV2 = vec_sld(p16uc_FORWARD, p16uc_FORWARD, 8);                                            //{ 8,9,10,11, 12,13,14,15, 0,1,2,3, 4,5,6,7 };
 #else
 static Packet16uc p16uc_COMPLEX32_REV2 = vec_sld(p16uc_PSET64_HI, p16uc_PSET64_LO, 8);                                            //{ 8,9,10,11, 12,13,14,15, 0,1,2,3, 4,5,6,7 };
-#endif // _BIG_ENDIAN
+#endif // EIGEN_ALTIVEC_BIG_ENDIAN
 
 #if EIGEN_HAS_BUILTIN(__builtin_prefetch) || EIGEN_COMP_GNUC
   #define EIGEN_PPC_PREFETCH(ADDR) __builtin_prefetch(ADDR);
@@ -946,7 +954,7 @@ template<typename Packet> EIGEN_STRONG_INLINE Packet p
 template<typename Packet> EIGEN_STRONG_INLINE Packet ploadu_common(const __UNPACK_TYPE__(Packet)* from)
 {
   EIGEN_DEBUG_ALIGNED_LOAD
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   Packet16uc MSQ, LSQ;
   Packet16uc mask;
   MSQ = vec_ld(0, (unsigned char *)from);          // most significant quadword
@@ -1061,7 +1069,7 @@ template<typename Packet> EIGEN_STRONG_INLINE void pst
 template<typename Packet> EIGEN_STRONG_INLINE void pstoreu_common(__UNPACK_TYPE__(Packet)*  to, const Packet& from)
 {
   EIGEN_DEBUG_UNALIGNED_STORE
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   // Taken from http://developer.apple.com/hardwaredrivers/ve/alignment.html
   // Warning: not thread safe!
   Packet16uc MSQ, LSQ, edges;
@@ -1447,7 +1455,7 @@ template<> EIGEN_STRONG_INLINE int predux<Packet4i>(co
 {
   Packet4i sum;
   sum = vec_sums(a, p4i_ZERO);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   sum = vec_sld(sum, p4i_ZERO, 12);
 #else
   sum = vec_sld(p4i_ZERO, sum, 4);
@@ -2262,7 +2270,7 @@ static Packet2d  p2d_MZERO = { -0.0, -0.0 };
 static Packet2d  p2d_ZERO = reinterpret_cast<Packet2d>(p4f_ZERO);
 static Packet2d  p2d_MZERO = { -0.0, -0.0 };
 
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet2d p2d_COUNTDOWN = reinterpret_cast<Packet2d>(vec_sld(reinterpret_cast<Packet4f>(p2d_ZERO), reinterpret_cast<Packet4f>(p2d_ONE), 8));
 #else
 static Packet2d p2d_COUNTDOWN = reinterpret_cast<Packet2d>(vec_sld(reinterpret_cast<Packet4f>(p2d_ONE), reinterpret_cast<Packet4f>(p2d_ZERO), 8));
@@ -2538,7 +2546,7 @@ EIGEN_ALWAYS_INLINE Packet4i shift_even_left(const Pac
   static const Packet16uc perm = {
       0x14, 0x15, 0x16, 0x17, 0x00, 0x01, 0x02, 0x03, 
       0x1c, 0x1d, 0x1e, 0x1f, 0x08, 0x09, 0x0a, 0x0b };
-  #ifdef  _BIG_ENDIAN
+  #if EIGEN_ALTIVEC_BIG_ENDIAN
     return vec_perm(p4i_ZERO, a, perm);
   #else
     return vec_perm(a, p4i_ZERO, perm);
@@ -2551,7 +2559,7 @@ EIGEN_ALWAYS_INLINE Packet4i shift_odd_right(const Pac
   static const Packet16uc perm = {
       0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x12, 0x13, 
       0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b };
-  #ifdef  _BIG_ENDIAN
+  #if EIGEN_ALTIVEC_BIG_ENDIAN
     return vec_perm(p4i_ZERO, a, perm);
   #else
     return vec_perm(a, p4i_ZERO, perm);
