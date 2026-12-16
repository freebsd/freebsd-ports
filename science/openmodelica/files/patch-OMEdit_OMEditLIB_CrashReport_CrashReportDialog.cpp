Fix build with Qt >= 6.12.0
 
Forward declaration of 'QFileInfo'

--- OMEdit/OMEditLIB/CrashReport/CrashReportDialog.cpp.orig	2025-11-24 16:18:03 UTC
+++ OMEdit/OMEditLIB/CrashReport/CrashReportDialog.cpp
@@ -37,6 +37,7 @@
 #include "GDBBacktrace.h"
 #include "Util/NetworkAccessManager.h"
 
+#include <QFileInfo>
 #include <QGridLayout>
 #include <QMessageBox>
 
