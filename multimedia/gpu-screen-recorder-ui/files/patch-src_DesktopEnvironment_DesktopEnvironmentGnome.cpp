--- src/DesktopEnvironment/DesktopEnvironmentGnome.cpp.orig	2026-12-11 11:14:15 UTC
+++ src/DesktopEnvironment/DesktopEnvironmentGnome.cpp
@@ -8,6 +8,7 @@
 #include <string.h>
 #include <strings.h>
 #include <sys/wait.h>
+#include <signal.h>
 
 namespace gsr {
     static constexpr std::string_view prefix_title = "Active window title set to: ";
