--- src/Standalone/supervisor.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/supervisor.cpp
@@ -4376,7 +4376,7 @@ bool Supervisor::Set_All_Value(void)
         }
         { // PaperEndDetection
             SDIInt current;
-            if (device_data.ScanArea.FixedSize == USER_DEFINE)
+            if (device_data.ScanArea.FixedSize == (DocumentSize)USER_DEFINE)
             {
                 current = device_data.ScanArea.PaperEndDetection.select;
             }
@@ -6012,7 +6012,7 @@ bool Supervisor::Set_Exclusion_Value(void)
         }
         { // PaperEndDetection
             SDIInt current;
-            if (device_data.ScanArea.FixedSize == USER_DEFINE)
+            if (device_data.ScanArea.FixedSize == (DocumentSize)USER_DEFINE)
             {
                 current = device_data.ScanArea.PaperEndDetection.select;
             }
