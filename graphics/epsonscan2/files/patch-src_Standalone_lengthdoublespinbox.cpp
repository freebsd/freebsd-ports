--- src/Standalone/lengthdoublespinbox.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/lengthdoublespinbox.cpp
@@ -129,7 +129,7 @@ bool LengthDoubleSpinBox::isUnit_inchi(void)
 
     if(units == unit_inchi){
         return true;
-    }else if(units == unit_mm){
+    }else{
         return false;
     }
 }
