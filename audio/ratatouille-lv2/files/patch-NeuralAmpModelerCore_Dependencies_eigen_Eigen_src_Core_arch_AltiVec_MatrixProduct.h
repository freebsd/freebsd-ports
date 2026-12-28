--- NeuralAmpModelerCore/Dependencies/eigen/Eigen/src/Core/arch/AltiVec/MatrixProduct.h.orig	2025-03-17 06:46:32 UTC
+++ NeuralAmpModelerCore/Dependencies/eigen/Eigen/src/Core/arch/AltiVec/MatrixProduct.h
@@ -1660,7 +1660,7 @@ EIGEN_ALWAYS_INLINE Packet bmask(const Index remaining
 EIGEN_ALWAYS_INLINE Packet bmask(const Index remaining_rows)
 {
 #if USE_P10_AND_PVIPR2_0
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return Packet(vec_reve(vec_genwm((1 << remaining_rows) - 1)));
 #else
   return Packet(vec_genwm((1 << remaining_rows) - 1));
@@ -1675,7 +1675,7 @@ EIGEN_ALWAYS_INLINE Packet2d bmask<Packet2d>(const Ind
 {
 #if USE_P10_AND_PVIPR2_0
   Packet2d mask2 = Packet2d(vec_gendm(remaining_rows));
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return preverse(mask2);
 #else
   return mask2;
@@ -2765,7 +2765,7 @@ EIGEN_ALWAYS_INLINE Packet4f oneConvertBF16Hi(Packet8u
 EIGEN_ALWAYS_INLINE Packet4f oneConvertBF16Hi(Packet8us data)
 {
   Packet8us z = pset1<Packet8us>(0);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return reinterpret_cast<Packet4f>(vec_mergeh(data, z));
 #else
   return reinterpret_cast<Packet4f>(vec_mergeh(z, data));
@@ -2775,7 +2775,7 @@ EIGEN_ALWAYS_INLINE Packet4f oneConvertBF16Lo(Packet8u
 EIGEN_ALWAYS_INLINE Packet4f oneConvertBF16Lo(Packet8us data)
 {
   Packet8us z = pset1<Packet8us>(0);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return reinterpret_cast<Packet4f>(vec_mergel(data, z));
 #else
   return reinterpret_cast<Packet4f>(vec_mergel(z, data));
@@ -2831,7 +2831,7 @@ EIGEN_ALWAYS_INLINE Packet4f oneConvertBF16Perm(Packet
 EIGEN_ALWAYS_INLINE Packet4f oneConvertBF16Perm(Packet8us data, Packet16uc mask)
 {
   Packet8us z = pset1<Packet8us>(0);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return reinterpret_cast<Packet4f>(vec_perm(data, z, mask));
 #else
   return reinterpret_cast<Packet4f>(vec_perm(z, data, mask));
