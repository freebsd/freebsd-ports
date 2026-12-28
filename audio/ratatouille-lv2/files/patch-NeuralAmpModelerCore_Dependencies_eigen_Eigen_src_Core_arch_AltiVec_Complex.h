--- NeuralAmpModelerCore/Dependencies/eigen/Eigen/src/Core/arch/AltiVec/Complex.h.orig	2025-03-17 06:46:32 UTC
+++ NeuralAmpModelerCore/Dependencies/eigen/Eigen/src/Core/arch/AltiVec/Complex.h
@@ -19,7 +19,7 @@ static Packet4ui  p4ui_CONJ_XOR = vec_mergeh((Packet4u
 
 static Packet4ui  p4ui_CONJ_XOR = vec_mergeh((Packet4ui)p4i_ZERO, (Packet4ui)p4f_MZERO);//{ 0x00000000, 0x80000000, 0x00000000, 0x80000000 };
 #ifdef EIGEN_VECTORIZE_VSX
-#if defined(_BIG_ENDIAN)
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet2ul  p2ul_CONJ_XOR1 = (Packet2ul) vec_sld((Packet4ui) p2d_MZERO, (Packet4ui) p2l_ZERO, 8);//{ 0x8000000000000000, 0x0000000000000000 };
 static Packet2ul  p2ul_CONJ_XOR2 = (Packet2ul) vec_sld((Packet4ui) p2l_ZERO,  (Packet4ui) p2d_MZERO, 8);//{ 0x8000000000000000, 0x0000000000000000 };
 #else
@@ -154,7 +154,7 @@ EIGEN_STRONG_INLINE Packet2cf pload2(const std::comple
   // Load two std::complex<float> from memory and combine
   __asm__ ("lxsdx %x0,%y1" : "=wa" (res0) : "Z" (from0));
   __asm__ ("lxsdx %x0,%y1" : "=wa" (res1) : "Z" (from1));
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   __asm__ ("xxpermdi %x0, %x1, %x2, 0" : "=wa" (res0) : "wa" (res0), "wa" (res1));
 #else
   __asm__ ("xxpermdi %x0, %x2, %x1, 0" : "=wa" (res0) : "wa" (res0), "wa" (res1));
