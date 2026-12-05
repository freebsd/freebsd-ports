--- src/ScanSDK/Src/SDK/supervisor.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/ScanSDK/Src/SDK/supervisor.cpp
@@ -3698,7 +3698,7 @@ bool Supervisor::Set_All_Value(void)
         }
         {// PaperEndDetection
             SDIInt current;
-            if(device_data.ScanArea.FixedSize == USER_DEFINE){
+            if(device_data.ScanArea.FixedSize == (DocumentSize)USER_DEFINE){
                 current =  device_data.ScanArea.PaperEndDetection.select;
             }else {
                 current = false;
@@ -5135,7 +5135,7 @@ bool Supervisor::Set_Exclusion_Value(void)
         }
         {// PaperEndDetection
             SDIInt current;
-            if(device_data.ScanArea.FixedSize == USER_DEFINE){
+            if(device_data.ScanArea.FixedSize == (DocumentSize)USER_DEFINE){
                 current =  device_data.ScanArea.PaperEndDetection.select;
             }else {
                 current = false;
