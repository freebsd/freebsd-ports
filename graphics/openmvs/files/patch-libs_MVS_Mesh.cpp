--- libs/MVS/Mesh.cpp.orig	2026-01-01 00:00:00 UTC
+++ libs/MVS/Mesh.cpp
@@ -31,6 +31,22 @@
 
 #include "Common.h"
 #include "Mesh.h"
+// Fix for vcglib compatibility with modern C++ standard library
+#include <algorithm>
+#include <random>
+namespace std {
+// Provide random_shuffle for C++14/17 when it's been removed
+template<class RandomIt, class RandomFunc>
+void random_shuffle(RandomIt first, RandomIt last, RandomFunc& r) {
+    std::shuffle(first, last, std::default_random_engine());
+}
+// Provide unary_function for vcglib
+template <typename ArgumentType, typename ResultType>
+struct unary_function {
+    typedef ArgumentType argument_type;
+    typedef ResultType result_type;
+};
+}
 // VCG: mesh reconstruction post-processing
 #define _SILENCE_STDEXT_HASH_DEPRECATION_WARNINGS
 #include <vcg/complex/complex.h>
