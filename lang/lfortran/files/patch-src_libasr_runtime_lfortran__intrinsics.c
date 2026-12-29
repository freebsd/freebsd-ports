--- src/libasr/runtime/lfortran_intrinsics.c.orig	2026-12-14 18:47:27 UTC
+++ src/libasr/runtime/lfortran_intrinsics.c
@@ -34,6 +34,78 @@
 #endif
 #endif
 
+#ifndef ccoshl
+long double complex
+ccoshl(long double complex z)
+{
+        long double x, y;
+
+        x = creall(z);
+        y = cimagl(z);
+
+        return (CMPLXL(coshl(x) * cosl(y), sinhl(x) * sinl(y)));
+}
+#endif
+
+#ifndef csinhl
+long double complex
+csinhl(long double complex z)
+{
+        long double x, y;
+
+        x = creall(z);
+        y = cimagl(z);
+
+        return (CMPLXL(sinhl(x) * cosl(y), coshl(x) * sinl(y)));
+}
+#endif
+
+#ifndef ctanhl
+long double complex
+ctanhl(long double complex z)
+{
+        long double x, y, denom;
+
+        x = creall(z);
+        y = cimagl(z);
+	denom = coshl(2.0L * x) + cosl(2.0L * y);
+
+	/* CMPLXL(sinhl(2*x) / d, sinl(2*y) / d) with d = coshl(2*x) + cosl(2*y) */
+
+        return (CMPLXL(sinhl(2.0L * x) / denom, sinl(2.0L * y) / denom));
+}
+#endif
+
+#ifndef ccosl
+long double complex
+ccosl(long double complex z)
+{
+
+        /* ccos(z) = ccosh(I * z) */
+        return (ccoshl(CMPLXL(-cimagl(z), creall(z))));
+}
+#endif
+
+#ifndef csinl
+long double complex
+csinl(long double complex z)
+{
+
+        /* csin(z) = csinh(I * z) */
+        return (csinhl(CMPLXL(-cimagl(z), creall(z))));
+}
+#endif
+
+#ifndef ctanl
+long double complex
+ctanl(long double complex z)
+{
+	/* ctanl(z) = -I * ctanhl(I * z) */
+	long double complex w = ctanhl(CMPLXL(-cimagl(z), creall(z)));
+	return (CMPLXL(cimagl(w), -creall(w)));
+}
+#endif
+
 #define PI 3.14159265358979323846
 // Enum for float format types to avoid string comparison
 typedef enum {
