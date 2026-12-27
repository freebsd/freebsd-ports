--- src/Controller/Src/Filter/ProcOrientation.hpp.orig	2026-11-13 08:55:16 UTC
+++ src/Controller/Src/Filter/ProcOrientation.hpp
@@ -82,6 +82,7 @@ class ProcOrientation : public Filter (private)
 			break;
 
 			case kSDIOrientationNone:
+			case kSDIOrientationAuto:
 			break;
 		}
 
