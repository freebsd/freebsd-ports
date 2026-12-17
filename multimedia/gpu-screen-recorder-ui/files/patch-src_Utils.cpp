--- src/Utils.cpp.orig	2026-12-11 11:14:15 UTC
+++ src/Utils.cpp
@@ -13,6 +13,7 @@
 #include <string.h>
 #include <sys/stat.h>
 #include <sys/wait.h>
+#include <signal.h>
 #include <time.h>
 extern "C" {
 #include <mgl/system/clock.h>
@@ -23,7 +24,7 @@ namespace gsr {
     static std::optional<std::string> get_xdg_autostart_content() {
         const char *args[] = {
             "/bin/sh", "-c",
-            "cat \"${XDG_CONFIG_HOME:-$HOME/.config}/autostart/gpu-screen-recorder-ui.desktop\"",
+            "cat \"${XDG_CONFIG_HOME:-$HOME/.config}/autostart/gpu-screen-recorder-ui.desktop\" 2>/dev/null",
             nullptr
         };
         std::string output;
