--- SavvyCAN.pro.orig	2026-12-02 02:09:56 UTC
+++ SavvyCAN.pro
@@ -51,6 +51,9 @@ SOURCES += main.cpp\
     qcpaxistickerhex.cpp \
     re/dbccomparatorwindow.cpp \
     mainwindow.cpp \
+    candataitemdelegate.cpp \
+    highlightitemdelegate.cpp \
+    highlightoverviewbar.cpp \
     canframemodel.cpp \
     simplecrypt.cpp \
     triggerdialog.cpp \
@@ -134,6 +137,9 @@ HEADERS  += mainwindow.h \
     re/searchwindow.cpp
 
 HEADERS  += mainwindow.h \
+    candataitemdelegate.h \
+    highlightitemdelegate.h \
+    highlightoverviewbar.h \
     can_structs.h \
     canbridgewindow.h \
     canframemodel.h \
