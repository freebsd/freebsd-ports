--- src/Standalone/custommessagebox.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/custommessagebox.cpp
@@ -160,7 +160,7 @@ void CustomMessageBox::ErrorMessageBox(Supervisor* sv,
             type = Critical;
             error_message = TranslationString::GetString().translation_str.E_ENV_001;
             sv->scanning_status = ERROR;
-        }else if(sv->m_LastError == kSDITransferEventTypeCancel){
+        }else if(sv->m_LastError == (SDIError)kSDITransferEventTypeCancel){
             return;
         }else if(sv->m_LastError == kSDIErrorDataSend){
             //データ送信エラーのダイアログ
