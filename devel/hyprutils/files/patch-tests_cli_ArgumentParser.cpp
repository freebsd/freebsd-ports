--- tests/cli/ArgumentParser.cpp.orig	2026-12-08 00:12:03 UTC
+++ tests/cli/ArgumentParser.cpp
@@ -2,6 +2,7 @@
 
 #include <gtest/gtest.h>
 
+#include <algorithm>
 #include <print>
 
 using namespace Hyprutils::CLI;
