--- src/Controller/Src/Filter/DTR.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Controller/Src/Filter/DTR.cpp
@@ -23,6 +23,9 @@ enum ReturnCode : int
     kResultIsBlackWhite = 21,
     kResultIsGray = 22
 };
+#if __FreeBSD__
+#include <sys/wait.h>
+#endif
 
 enum OpeType : int 
 {
@@ -655,7 +658,7 @@ ESNumber CustomSkipLevelAsPercent(ESNumber inLevel)
         dtrExecCommand << " ";
         dtrExecCommand << "0";
         dtrExecCommand << " ";
-        dtrExecCommand << (keyMgr->GetValueInt(kSDIAutoColorPixelTypeKey) == kSDIAutoColorPixelTypeAuto) ? 1 : 0;
+        dtrExecCommand << ((keyMgr->GetValueInt(kSDIAutoColorPixelTypeKey) == kSDIAutoColorPixelTypeAuto) ? 1 : 0);
         dtrExecCommand << " ";
         dtrExecCommand << keyMgr->GetValueInt(kSDIAutoColorPixelLevelKey);
 
