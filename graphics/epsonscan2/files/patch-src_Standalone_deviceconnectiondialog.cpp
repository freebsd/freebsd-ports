--- src/Standalone/deviceconnectiondialog.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/deviceconnectiondialog.cpp
@@ -127,7 +127,7 @@ void DetectAlertGlassDirty(SDIScannerDriver *driver, S
         {
             if (!tmpdir.exists(dir_name.c_str()))
                 tmpdir.mkdir(dir_name.c_str());
-            if (!QProcess::startDetached(executable))
+            if (!QProcess::startDetached(exeapp, {arg1, arg2, arg3, "A_UI_006", std::to_string( 1).c_str()}))
             {
                 qCritical() << "Cannot start program";
             }
@@ -148,6 +148,7 @@ void DetectAlertGlassDirty(SDIScannerDriver *driver, S
         QString arg2;
         QString arg3;
         QString executable;
+        QString alert_tag;
 
         if (event == kSDIInterruptEventTypeGlassFlatbedModel)
         {
@@ -157,6 +158,7 @@ void DetectAlertGlassDirty(SDIScannerDriver *driver, S
 
             // epsonscan2alertディレクトリが存在しなければ作成する
             dir_name = dir_name + "A_UNIT_015";
+            alert_tag = "A_UNIT_015";
         }
         else
         {
@@ -166,6 +168,7 @@ void DetectAlertGlassDirty(SDIScannerDriver *driver, S
 
             // epsonscan2alertディレクトリが存在しなければ作成する
             dir_name = dir_name + "A_UNIT_008";
+            alert_tag = "A_UNIT_008";
         }
 
         if (!tmpdir.exists(dir_name.c_str()))
@@ -173,7 +176,7 @@ void DetectAlertGlassDirty(SDIScannerDriver *driver, S
             if (!tmpdir.exists(dir_name.c_str()))
                 tmpdir.mkdir(dir_name.c_str());
 
-            if (!QProcess::startDetached(executable))
+            if (!QProcess::startDetached(exeapp, {arg1, arg2, arg3, alert_tag, std::to_string( 2).c_str()}))
             {
                 qCritical() << "Cannot start program";
             }
