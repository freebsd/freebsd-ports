--- test/gtest/uct/test_p2p_rma.cc.orig	2026-12-07 03:08:55 UTC
+++ test/gtest/uct/test_p2p_rma.cc
@@ -7,6 +7,7 @@
 
 #include "test_p2p_rma.h"
 
+#include <sys/wait.h>
 #include <functional>
 
 
