--- test/gtest/uct/test_md.cc.orig	2026-12-07 03:08:55 UTC
+++ test/gtest/uct/test_md.cc
@@ -26,6 +26,7 @@ extern "C" {
 #include <uct/ib/base/ib_md.h>
 #endif
 }
+#include <sys/wait.h>
 #include <sys/resource.h>
 #include <net/if_arp.h>
 #include <ifaddrs.h>
