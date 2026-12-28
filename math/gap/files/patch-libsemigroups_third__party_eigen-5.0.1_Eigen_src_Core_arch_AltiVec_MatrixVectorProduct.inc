--- pkg/semigroups/libsemigroups/third_party/eigen-5.0.1/Eigen/src/Core/arch/AltiVec/MatrixVectorProduct.inc.orig	2026-12-28 16:21:04 UTC
+++ pkg/semigroups/libsemigroups/third_party/eigen-5.0.1/Eigen/src/Core/arch/AltiVec/MatrixVectorProduct.inc
@@ -785,7 +785,7 @@ EIGEN_ALWAYS_INLINE void preduxVecResults2VSX(Packet4f
     acc[k][0] += vec_sld(acc[k][0], acc[k][0], 8);
   } else {
     acc[k][0] += vec_sld(acc[k][0], acc[k][0], 8);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
     acc[k][0] += vec_sld(acc[k][0], acc[k][0], 12);
 #else
     acc[k][0] += vec_sld(acc[k][0], acc[k][0], 4);
@@ -812,7 +812,7 @@ EIGEN_ALWAYS_INLINE Packet8us loadPacketPartialZero(Pa
 #ifndef _ARCH_PWR9
 EIGEN_ALWAYS_INLINE Packet8us loadPacketPartialZero(Packet8us data, Index extra_cols) {
   Packet16uc shift = pset1<Packet16uc>(8 * 2 * (8 - extra_cols));
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return reinterpret_cast<Packet8us>(vec_slo(vec_sro(reinterpret_cast<Packet16uc>(data), shift), shift));
 #else
   return reinterpret_cast<Packet8us>(vec_sro(vec_slo(reinterpret_cast<Packet16uc>(data), shift), shift));
@@ -974,7 +974,7 @@ const Packet16uc p16uc_COMPLEX64_XORFLIP = {0x88, 0x99
 const Packet16uc p16uc_COMPLEX64_XORFLIP = {0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,
                                             0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77};
 
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 const Packet16uc p16uc_COMPLEX32_CONJ_XOR = {0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00,
                                              0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00};
 const Packet16uc p16uc_COMPLEX64_CONJ_XOR = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
@@ -1002,7 +1002,7 @@ const Packet16uc p16uc_COMPLEX64_NEGATE = {0x00, 0x00,
                                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80};
 #endif
 
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 #define COMPLEX_DELTA 0
 #else
 #define COMPLEX_DELTA 2
