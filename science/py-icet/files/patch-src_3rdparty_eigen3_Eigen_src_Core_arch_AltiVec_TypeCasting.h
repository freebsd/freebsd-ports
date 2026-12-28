--- src/3rdparty/eigen3/Eigen/src/Core/arch/AltiVec/TypeCasting.h.orig	2026-09-05 15:39:10 UTC
+++ src/3rdparty/eigen3/Eigen/src/Core/arch/AltiVec/TypeCasting.h
@@ -101,7 +101,7 @@ EIGEN_STRONG_INLINE Packet4f pcast<Packet8bf, Packet4f
 template <>
 EIGEN_STRONG_INLINE Packet4f pcast<Packet8bf, Packet4f>(const Packet8bf& a) {
   Packet8us z = pset1<Packet8us>(0);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return reinterpret_cast<Packet4f>(vec_mergeh(a.m_val, z));
 #else
   return reinterpret_cast<Packet4f>(vec_mergeh(z, a.m_val));
