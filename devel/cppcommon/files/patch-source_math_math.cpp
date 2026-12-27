https://github.com/chronoxor/CppCommon/pull/41

--- source/math/math.cpp.orig	2026-02-27 14:10:30 UTC
+++ source/math/math.cpp
@@ -7,6 +7,7 @@
 */
 
 #include "math/math.h"
+#include "common/uint128.h"
 
 #if defined(_MSC_VER)
 #include <intrin.h>
@@ -304,7 +305,7 @@ done:
 #pragma warning(pop)
 #endif
 #else
-    #error MulDiv64 is no supported!
+    return (uint64_t)(uint128_t(operant) * multiplier / divider);
 #endif
 }
 
