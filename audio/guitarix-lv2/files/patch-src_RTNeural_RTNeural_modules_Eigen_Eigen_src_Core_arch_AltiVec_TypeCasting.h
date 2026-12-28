--- src/RTNeural/RTNeural/modules/Eigen/Eigen/src/Core/arch/AltiVec/TypeCasting.h.orig	2024-02-22 19:07:56 UTC
+++ src/RTNeural/RTNeural/modules/Eigen/Eigen/src/Core/arch/AltiVec/TypeCasting.h
@@ -113,7 +113,7 @@ template<> EIGEN_STRONG_INLINE Packet4f pcast<Packet8b
 
 template<> EIGEN_STRONG_INLINE Packet4f pcast<Packet8bf, Packet4f>(const Packet8bf& a) {
   Packet8us z = pset1<Packet8us>(0);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   return reinterpret_cast<Packet4f>(vec_mergeh(a.m_val, z));
 #else
   return reinterpret_cast<Packet4f>(vec_mergeh(z, a.m_val));
