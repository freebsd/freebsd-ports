--- src/Controller/Src/EntryPoints.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Controller/Src/EntryPoints.cpp
@@ -343,6 +343,8 @@ SDIError SDIScannerDriver_GetNextTransferEvent(SDIScan
 						}
 						break;
 
+      case kEventTypePaperJam:
+      break;
 
 						case kEventTypeComplete:
 						{
