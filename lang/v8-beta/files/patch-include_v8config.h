--- include/v8config.h.orig
+++ include/v8config.h
@@ -19,6 +19,11 @@
 path. Add it with -I<path> to the command line
 #endif
 #include "v8-gn.h"  // NOLINT(build/include_directory)
+#elif __has_include("v8-capped/v8-gn.h")
+// Embedders that do not take the flags of pkg-config(1) get the configuration
+// of the default libv8 (lang/v8-beta, flavor capped).  It must match the one
+// libv8 was built with, or v8::V8::Initialize() aborts.
+#include "v8-capped/v8-gn.h"  // NOLINT(build/include_directory)
 #endif
 
 #include <memory>
