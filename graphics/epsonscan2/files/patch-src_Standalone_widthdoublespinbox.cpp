--- src/Standalone/widthdoublespinbox.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/widthdoublespinbox.cpp
@@ -112,7 +112,7 @@ bool WidthDoubleSpinBox::isUnit_inchi(void)
 
     if(units == unit_inchi){
         return true;
-    }else if(units == unit_mm){
+    }else{
         return false;
     }
 }
