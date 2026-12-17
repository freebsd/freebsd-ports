--- src/Config.cpp.orig	2026-12-11 11:14:15 UTC
+++ src/Config.cpp
@@ -11,6 +11,7 @@
 #include <libgen.h>
 #include <string.h>
 #include <assert.h>
+#include <errno.h>
 #include <mglpp/window/Keyboard.hpp>
 
 #define FORMAT_I32 "%" PRIi32
@@ -781,7 +782,8 @@ namespace gsr {
         const std::string config_path = get_config_path();
         std::string file_content;
         if(!file_get_content(config_path.c_str(), file_content)) {
-            fprintf(stderr, "Warning: Failed to read config file: %s\n", config_path.c_str());
+            if(errno != ENOENT)
+                fprintf(stderr, "Warning: Failed to read config file: %s\n", config_path.c_str());
             return config;
         }
 
