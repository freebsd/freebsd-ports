--- src/DesktopEnvironment/DesktopEnvironmentKde.cpp.orig	2026-12-11 11:14:15 UTC
+++ src/DesktopEnvironment/DesktopEnvironmentKde.cpp
@@ -4,6 +4,7 @@
 #include <stdlib.h>
 #include <fcntl.h>
 #include <sys/wait.h>
+#include <signal.h>
 
 namespace gsr {
     static constexpr std::string_view prefix_title = "Active window title set to: ";
