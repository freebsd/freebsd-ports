--- ui/gfx/font_fallback_linux.cc.orig	2026-12-02 00:03:02 UTC
+++ ui/gfx/font_fallback_linux.cc
@@ -29,6 +29,8 @@
 #include "ui/gfx/linux/fontconfig_util.h"
 #include "ui/gfx/platform_font.h"
 
+#include <unistd.h>
+
 namespace gfx {
 
 namespace {
