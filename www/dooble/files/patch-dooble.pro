--- dooble.pro.orig	2026-12-25 16:26:42 UTC
+++ dooble.pro
@@ -10,7 +10,7 @@ freebsd-* {
 } else {
 versionAtLeast(QT_VERSION, 6.0.0) {
 freebsd-* {
-CONVERT_DICT = "/usr/local/libexec/qt6/qwebengine_convert_dict"
+CONVERT_DICT = "%%LOCALBASE%%/libexec/qt6/qwebengine_convert_dict"
 } else:win32 {
 qtPrepareTool(CONVERT_DICT, qwebengine_convert_dict)
 } else {
@@ -207,7 +207,7 @@ freebsd-* {
 build_deb.bash =
 
 freebsd-* {
-exists(/usr/local/include/gpgme.h) {
+exists(%%LOCALBASE%%/include/gpgme.h) {
 DEFINES += DOOBLE_PEEKABOO
 LIBS    += -lgpgme
 message("Discovered gpgme.h. Peekaboo activated!")
@@ -281,11 +281,13 @@ QMAKE_CXXFLAGS_RELEASE += -O3 \
                           -Werror \
                           -Wextra \
                           -Wformat=2 \
-                          -Wold-style-cast \
+                          -Wno-old-style-cast \
                           -Woverloaded-virtual \
                           -Wpointer-arith \
                           -Wstack-protector \
                           -Wstrict-overflow=5 \
+                          -Wno-c++20-attribute-extensions \
+                          -Wno-c++26-extensions \
                           -Wundef \
                           -Wzero-as-null-pointer-constant \
                           -fPIE \
@@ -307,8 +309,9 @@ QMAKE_CXXFLAGS_RELEASE += -O3 \
                           -Wextra \
                           -Wformat=2 \
                           -Wno-c++20-attribute-extensions \
+                          -Wno-c++26-extensions \
                           -Wno-gnu-include-next \
-                          -Wold-style-cast \
+                          -Wno-old-style-cast \
                           -Woverloaded-virtual \
                           -Wpointer-arith \
                           -Wstack-protector \
@@ -363,7 +366,7 @@ QMAKE_CXXFLAGS_RELEASE += -O3 \
                           -Wformat=2 \
                           -Wlogical-op \
                           -Wno-deprecated-copy \
-                          -Wold-style-cast \
+                          -Wno-old-style-cast \
                           -Woverloaded-virtual \
                           -Wpointer-arith \
                           -Wstack-protector \
@@ -372,6 +375,8 @@ QMAKE_CXXFLAGS_RELEASE += -O3 \
                           -Wtrampolines \
                           -Wundef \
                           -Wzero-as-null-pointer-constant \
+                          -Wno-c++20-attribute-extensions \
+                          -Wno-c++26-extensions \
                           -fstack-clash-protection \
                           -fstack-protector-all \
                           -funroll-loops \
