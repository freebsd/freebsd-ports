--- src/Standalone/commandlinemode.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/commandlinemode.cpp
@@ -658,7 +658,7 @@ void CommandLineMode::ErrorMessage(SDIError outError)
             //Pager Edge Sensor エラー時の復帰ダイアログ
             error_message = "ERROR : PE sensor error.";
         }else  if(outError == kSDIErrorDeviceInBusy){
-            error_message = "kSDIErrorDeviceInBusy";
+            error_message = "ERROR : kSDIErrorDeviceInBusy";
         }else  if(outError == kSDIErrorCoverOpen){
             //ADFカバーオープンエラー
             error_message = "ERROR : ADF or ADF cover is open. Close it and reload the originals.";
@@ -689,6 +689,8 @@ void CommandLineMode::ErrorMessage(SDIError outError)
         }else if(outError == kSDIErrorUserAuthEnabled){
             //本体認証モードエラー
             error_message = "ERROR : Scanning from Epson Scan 2 is not allowed because the authentication function for the scanner is enabled.";
+        }else if(outError == kSDIErrorInvalidResponse){
+            error_message = "ERROR : kSDIErrorInvalidResponse";
         }else if(outError == kSDIErrorPaperRemoveError){
             //
             error_message = "ERROR : Remove the original.";
