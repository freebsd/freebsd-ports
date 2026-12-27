--- src/ScanSDK/Src/SDK/OcrEngineYnd.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/ScanSDK/Src/SDK/OcrEngineYnd.cpp
@@ -183,7 +183,7 @@ DWORD COcrEngineYnd::exeRecognize(HANDLE
 						{
 							//printf("%x ", pChar[i].wChar);
 							//uint16_t swapped = (pChar[i].wChar >> 8) | (pChar[i].wChar << 8);
-							Result = Result.append(1, pChar[i].wChar);
+							Result = Result.append(1, (char16_t)pChar[i].wChar);
 						}
 					}
 				} else {
