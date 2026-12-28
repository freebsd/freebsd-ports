--- third_party/eigen/Eigen/src/Core/arch/AltiVec/TypeCasting.h.orig	2022-11-09 12:37:21 UTC
+++ third_party/eigen/Eigen/src/Core/arch/AltiVec/TypeCasting.h
@@ -102,7 +102,7 @@ EIGEN_STRONG_INLINE Packet4f pcast<Packet8bf, Packet4f
 template <>
 EIGEN_STRONG_INLINE Packet4f pcast<Packet8bf, Packet4f>(const Packet8bf& a) {
   Packet8us z = pset1<Packet8us>(0);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return reinterpret_cast<Packet4f>(vec_mergeh(a.m_val, z));
 #else
   return reinterpret_cast<Packet4f>(vec_mergeh(z, a.m_val));
