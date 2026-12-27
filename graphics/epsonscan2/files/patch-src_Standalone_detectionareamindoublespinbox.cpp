--- src/Standalone/detectionareamindoublespinbox.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/detectionareamindoublespinbox.cpp
@@ -93,7 +93,7 @@ bool DetectionAreaMinDoubleSpinBox::isUnit_inchi(void)
 
     if(units == unit_inchi){
         return true;
-    }else if(units == unit_mm){
+    }else{
         return false;
     }
 }
