--- src/Config.cpp.orig	2026-12-22 20:24:14 UTC
+++ src/Config.cpp
@@ -11,6 +11,7 @@
 #include <libgen.h>
 #include <string.h>
 #include <assert.h>
+#include <errno.h>
 #include <mglpp/window/Keyboard.hpp>
 
 #define FORMAT_I32 "%" PRIi32
@@ -784,7 +785,7 @@ namespace gsr {
         const std::string config_path = get_config_path();
         std::string file_content;
         if(!file_get_content(config_path.c_str(), file_content)) {
-            if(errno != ENONET)
+            if(errno != ENOENT)
                 fprintf(stderr, "Warning: Failed to read config file: %s\n", config_path.c_str());
             return config;
         }
