--- pkg/semigroups/libsemigroups/third_party/eigen-5.0.1/Eigen/src/Core/arch/AltiVec/MatrixProductMMAbfloat16.h.orig	2026-12-28 16:21:04 UTC
+++ pkg/semigroups/libsemigroups/third_party/eigen-5.0.1/Eigen/src/Core/arch/AltiVec/MatrixProductMMAbfloat16.h
@@ -574,7 +574,7 @@ EIGEN_ALWAYS_INLINE void preduxVecResults2(Packet4f (&
   } else {
     acc[k][0] = vec_mergeh(acc[k][0], acc[k][1]);
     acc[k][0] += vec_mergel(acc[k][2], acc[k][3]);
-#ifdef _BIG_ENDIAN
+#if EIGEN_ALTIVEC_BIG_ENDIAN
     acc[k][0] += vec_sld(acc[k][0], acc[k][0], 12);
 #else
     acc[k][0] += vec_sld(acc[k][0], acc[k][0], 4);
