--- src/pfs/pfsutils.cpp.orig	2026-12-01 23:29:27 UTC
+++ src/pfs/pfsutils.cpp
@@ -56,6 +56,10 @@ string getColorspaceString(ColorSpace cs){
         return "HLG YCbCr 2020";
     case CS_RGB2020:
         return "RGB2020";
+    case CS_YUV:
+        return "YUV";
+    case CS_Yxy:
+        return "Yxy";
 	default:
 		return "Unknown";
   }
