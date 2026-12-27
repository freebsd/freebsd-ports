--- src/Standalone/mainwindow.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/mainwindow.cpp
@@ -873,7 +873,7 @@ bool MainWindow::SelectionRestrictions(int value){
     }
 
     if(obj == ui->Resolution_comb){
-        if(ui->Document_size_comb->current_item == USER_DEFINE){
+        if(ui->Document_size_comb->current_item == (DocumentSize)USER_DEFINE){
             return UserDefineSizeRestrictions();
         }else if(ui->Document_size_comb->current_item == Auto_Detect_long){
             // - 長尺自動で解像度が600dpiより大きい場合
@@ -1741,7 +1741,7 @@ bool MainWindow::CheckAutoFunctionalUnit(bool isPrevie
         if(isPreview && sv->device_data.FunctionalUnit_Auto){
             if(sv->GetPaperLoadedStatus()){
                 //adf scan
-                if(sv->m_Preview_FunctionalUnit == kSDIFunctionalUnitDocumentFeeder){
+                if(sv->m_Preview_FunctionalUnit == (FunctionalUnit)kSDIFunctionalUnitDocumentFeeder){
                     sv->device_data.FunctionalUnit.select = kSDIFunctionalUnitDocumentFeeder;
                 }else {
                     if(m_messageBox->CreateSelectableMessageBox(TranslationString::GetString().translation_str.C_UI_005, Warning)){
@@ -1758,7 +1758,7 @@ bool MainWindow::CheckAutoFunctionalUnit(bool isPrevie
                 }
             }else {
                 //fb scan
-                if(sv->m_Preview_FunctionalUnit == kSDIFunctionalUnitFlatbed){
+                if(sv->m_Preview_FunctionalUnit == (FunctionalUnit)kSDIFunctionalUnitFlatbed){
                     sv->device_data.FunctionalUnit.select = kSDIFunctionalUnitFlatbed;
                 }else {
                     if(m_messageBox->CreateSelectableMessageBox(TranslationString::GetString().translation_str.C_UI_005, Warning)){
@@ -1899,7 +1899,7 @@ bool MainWindow::CheckBeforeScan(bool isPreview)
     }
     // - 長尺スキャンとなる原稿サイズが選択されてた場合のポップアップメッセージ表示
     if(!sv->device_data.DNShow_LongPaperWarning_dialog){
-        if(ui->Document_size_comb->current_item == USER_DEFINE){
+        if(ui->Document_size_comb->current_item == (DocumentSize)USER_DEFINE){
             if(this->CheckLongPaperMode()){
                 sv->device_data.DNShow_LongPaperWarning_dialog = m_messageBox->CreateMessageBox(TranslationString::GetString().translation_str.A_UI_005, TranslationString::GetString().translation_str.VERSION_003, Information, true);
             }
