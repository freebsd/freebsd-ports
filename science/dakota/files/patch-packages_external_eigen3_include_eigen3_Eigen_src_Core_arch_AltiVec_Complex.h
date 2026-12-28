--- packages/external/eigen3/include/eigen3/Eigen/src/Core/arch/AltiVec/Complex.h.orig	2025-11-13 15:13:35 UTC
+++ packages/external/eigen3/include/eigen3/Eigen/src/Core/arch/AltiVec/Complex.h
@@ -17,7 +17,7 @@ static Packet4ui  p4ui_CONJ_XOR = vec_mergeh((Packet4u
 
 static Packet4ui  p4ui_CONJ_XOR = vec_mergeh((Packet4ui)p4i_ZERO, (Packet4ui)p4f_MZERO);//{ 0x00000000, 0x80000000, 0x00000000, 0x80000000 };
 #ifdef __VSX__
-#if defined(_BIG_ENDIAN)
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet2ul  p2ul_CONJ_XOR1 = (Packet2ul) vec_sld((Packet4ui) p2d_MZERO, (Packet4ui) p2l_ZERO, 8);//{ 0x8000000000000000, 0x0000000000000000 };
 static Packet2ul  p2ul_CONJ_XOR2 = (Packet2ul) vec_sld((Packet4ui) p2l_ZERO,  (Packet4ui) p2d_MZERO, 8);//{ 0x8000000000000000, 0x0000000000000000 };
 #else
@@ -152,7 +152,7 @@ template<> EIGEN_STRONG_INLINE Packet2cf preduxp<Packe
 template<> EIGEN_STRONG_INLINE Packet2cf preduxp<Packet2cf>(const Packet2cf* vecs)
 {
   Packet4f b1, b2;
-#ifdef _BIG_ENDIAN  
+#if EIGEN_ALTIVEC_BIG_ENDIAN  
   b1 = vec_sld(vecs[0].v, vecs[1].v, 8);
   b2 = vec_sld(vecs[1].v, vecs[0].v, 8);
 #else
@@ -182,7 +182,7 @@ struct palign_impl<Offset,Packet2cf>
   {
     if (Offset==1)
     {
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
       first.v = vec_sld(first.v, second.v, 8);
 #else
       first.v = vec_sld(second.v, first.v, 8);
