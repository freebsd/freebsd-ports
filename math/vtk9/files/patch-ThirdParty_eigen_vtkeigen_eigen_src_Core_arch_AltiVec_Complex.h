--- ThirdParty/eigen/vtkeigen/eigen/src/Core/arch/AltiVec/Complex.h.orig	2026-12-21 19:11:00 UTC
+++ ThirdParty/eigen/vtkeigen/eigen/src/Core/arch/AltiVec/Complex.h
@@ -17,7 +17,7 @@ static Packet4ui  p4ui_CONJ_XOR = vec_mergeh((Packet4u
 
 static Packet4ui  p4ui_CONJ_XOR = vec_mergeh((Packet4ui)p4i_ZERO, (Packet4ui)p4f_MZERO);//{ 0x00000000, 0x80000000, 0x00000000, 0x80000000 };
 #ifdef __VSX__
-#if defined(_BIG_ENDIAN)
+#if EIGEN_ALTIVEC_BIG_ENDIAN
 static Packet2ul  p2ul_CONJ_XOR1 = (Packet2ul) vec_sld((Packet4ui) p2d_MZERO, (Packet4ui) p2l_ZERO, 8);//{ 0x8000000000000000, 0x0000000000000000 };
 static Packet2ul  p2ul_CONJ_XOR2 = (Packet2ul) vec_sld((Packet4ui) p2l_ZERO,  (Packet4ui) p2d_MZERO, 8);//{ 0x8000000000000000, 0x0000000000000000 };
 #else
@@ -100,6 +100,7 @@ template<> struct packet_traits<std::complex<float> > 
     HasAbs2   = 0,
     HasMin    = 0,
     HasMax    = 0,
+    HasSqrt   = 1,
 #ifdef __VSX__
     HasBlend  = 1,
 #endif
@@ -133,7 +134,7 @@ EIGEN_STRONG_INLINE Packet2cf pload2(const std::comple
 #ifdef __VSX__
   __asm__ ("lxsdx %x0,%y1" : "=wa" (res0) : "Z" (*from0));
   __asm__ ("lxsdx %x0,%y1" : "=wa" (res1) : "Z" (*from1));
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   __asm__ ("xxpermdi %x0, %x1, %x2, 0" : "=wa" (res0) : "wa" (res0), "wa" (res1));
 #else
   __asm__ ("xxpermdi %x0, %x2, %x1, 0" : "=wa" (res0) : "wa" (res0), "wa" (res1));
@@ -320,6 +321,7 @@ template<> struct packet_traits<std::complex<double> >
     HasAbs2   = 0,
     HasMin    = 0,
     HasMax    = 0,
+    HasSqrt   = 1,
     HasSetLinear = 0
   };
 };
