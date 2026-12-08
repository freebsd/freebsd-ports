--- runtime/bin/namespace_linux.cc.orig	2026-12-08 08:01:08 UTC
+++ runtime/bin/namespace_linux.cc
@@ -11,6 +11,7 @@
 #include <fcntl.h>
 
 #include "bin/file.h"
+#include "platform/largefile.h"
 #include "platform/signal_blocker.h"
 #include "platform/text_buffer.h"
 
