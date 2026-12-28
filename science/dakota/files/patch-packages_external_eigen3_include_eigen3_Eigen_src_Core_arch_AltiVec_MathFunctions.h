--- packages/external/eigen3/include/eigen3/Eigen/src/Core/arch/AltiVec/MathFunctions.h.orig	2025-11-13 15:13:35 UTC
+++ packages/external/eigen3/include/eigen3/Eigen/src/Core/arch/AltiVec/MathFunctions.h
@@ -299,7 +299,7 @@ Packet2d pexp<Packet2d>(const Packet2d& _x)
   static const Packet16uc perm = {
     0x14, 0x15, 0x16, 0x17, 0x00, 0x01, 0x02, 0x03, 
     0x1c, 0x1d, 0x1e, 0x1f, 0x08, 0x09, 0x0a, 0x0b };
-#ifdef  _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
   emm0 = reinterpret_cast<Packet2l>(vec_perm(p4i_ZERO, emm04i, perm));
 #else
   emm0 = reinterpret_cast<Packet2l>(vec_perm(emm04i, p4i_ZERO, perm));
