--- runtime/bin/eventhandler_linux.cc.orig	2026-12-08 08:01:08 UTC
+++ runtime/bin/eventhandler_linux.cc
@@ -3,7 +3,8 @@
 // BSD-style license that can be found in the LICENSE file.
 
 #include "platform/globals.h"
-#if defined(DART_HOST_OS_LINUX) || defined(DART_HOST_OS_ANDROID)
+#if (defined(DART_HOST_OS_LINUX) && !defined(__FreeBSD__)) ||               \
+    defined(DART_HOST_OS_ANDROID)
 
 #include "bin/eventhandler.h"
 #include "bin/eventhandler_linux.h"
@@ -430,4 +431,5 @@ uint32_t EventHandlerImplementation::GetHashmapHashFro
 }  // namespace bin
 }  // namespace dart
 
-#endif  // defined(DART_HOST_OS_LINUX) || defined(DART_HOST_OS_ANDROID)
+#endif  // (defined(DART_HOST_OS_LINUX) && !defined(__FreeBSD__)) ||
+        // defined(DART_HOST_OS_ANDROID)
