--- NeuralAmpModelerCore/Dependencies/eigen/Eigen/src/Core/arch/AltiVec/MatrixProductMMAbfloat16.h.orig	2025-03-17 06:46:32 UTC
+++ NeuralAmpModelerCore/Dependencies/eigen/Eigen/src/Core/arch/AltiVec/MatrixProductMMAbfloat16.h
@@ -546,7 +546,7 @@ EIGEN_ALWAYS_INLINE void preduxVecResults2(Packet4f (&
   } else {
     acc[k][0] = vec_mergeh(acc[k][0], acc[k][1]);
     acc[k][0] += vec_mergel(acc[k][2], acc[k][3]);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
     acc[k][0] += vec_sld(acc[k][0], acc[k][0], 12);
 #else
     acc[k][0] += vec_sld(acc[k][0], acc[k][0], 4);
