--- third_party/eigen/Eigen/src/Core/arch/AltiVec/MatrixProduct.h.orig	2022-11-09 12:37:21 UTC
+++ third_party/eigen/Eigen/src/Core/arch/AltiVec/MatrixProduct.h
@@ -1677,7 +1677,7 @@ EIGEN_ALWAYS_INLINE Packet bmask(const Index remaining
 template <typename Packet>
 EIGEN_ALWAYS_INLINE Packet bmask(const Index remaining_rows) {
 #if USE_P10_AND_PVIPR2_0
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return Packet(vec_reve(vec_genwm((1 << remaining_rows) - 1)));
 #else
   return Packet(vec_genwm((1 << remaining_rows) - 1));
@@ -1691,7 +1691,7 @@ EIGEN_ALWAYS_INLINE Packet2d bmask<Packet2d>(const Ind
 EIGEN_ALWAYS_INLINE Packet2d bmask<Packet2d>(const Index remaining_rows) {
 #if USE_P10_AND_PVIPR2_0
   Packet2d mask2 = Packet2d(vec_gendm(remaining_rows));
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return preverse(mask2);
 #else
   return mask2;
@@ -2688,7 +2688,7 @@ EIGEN_ALWAYS_INLINE Packet4f oneConvertBF16Hi(const Pa
 
 EIGEN_ALWAYS_INLINE Packet4f oneConvertBF16Hi(const Packet8us& data) {
   Packet8us z = pset1<Packet8us>(0);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return reinterpret_cast<Packet4f>(vec_mergeh(data, z));
 #else
   return reinterpret_cast<Packet4f>(vec_mergeh(z, data));
@@ -2697,7 +2697,7 @@ EIGEN_ALWAYS_INLINE Packet4f oneConvertBF16Lo(const Pa
 
 EIGEN_ALWAYS_INLINE Packet4f oneConvertBF16Lo(const Packet8us& data) {
   Packet8us z = pset1<Packet8us>(0);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return reinterpret_cast<Packet4f>(vec_mergel(data, z));
 #else
   return reinterpret_cast<Packet4f>(vec_mergel(z, data));
@@ -2749,7 +2749,7 @@ EIGEN_ALWAYS_INLINE Packet4f oneConvertBF16Perm(const 
 
 EIGEN_ALWAYS_INLINE Packet4f oneConvertBF16Perm(const Packet8us& data, const Packet16uc& mask) {
   Packet8us z = pset1<Packet8us>(0);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return reinterpret_cast<Packet4f>(vec_perm(data, z, mask));
 #else
   return reinterpret_cast<Packet4f>(vec_perm(z, data, mask));
