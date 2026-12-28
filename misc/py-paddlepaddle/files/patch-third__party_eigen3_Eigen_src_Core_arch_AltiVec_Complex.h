--- third_party/eigen3/Eigen/src/Core/arch/AltiVec/Complex.h.orig	2021-03-15 20:32:24 UTC
+++ third_party/eigen3/Eigen/src/Core/arch/AltiVec/Complex.h
@@ -17,7 +17,7 @@ static Packet4ui  p4ui_CONJ_XOR = vec_mergeh((Packet4u
 
 static Packet4ui  p4ui_CONJ_XOR = vec_mergeh((Packet4ui)p4i_ZERO, (Packet4ui)p4f_MZERO);//{ 0x00000000, 0x80000000, 0x00000000, 0x80000000 };
 #ifdef __VSX__
-#if defined(_BIG_ENDIAN)
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet2ul  p2ul_CONJ_XOR1 = (Packet2ul) vec_sld((Packet4ui) p2d_MZERO, (Packet4ui) p2l_ZERO, 8);//{ 0x8000000000000000, 0x0000000000000000 };
 static Packet2ul  p2ul_CONJ_XOR2 = (Packet2ul) vec_sld((Packet4ui) p2l_ZERO,  (Packet4ui) p2d_MZERO, 8);//{ 0x8000000000000000, 0x0000000000000000 };
 #else
