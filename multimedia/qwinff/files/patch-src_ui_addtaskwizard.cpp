--- src/ui/addtaskwizard.cpp.orig	2026-12-21 10:38:39 UTC
+++ src/ui/addtaskwizard.cpp
@@ -231,7 +231,7 @@ void AddTaskWizard::slotExtensionSelecte
 
     ui->cbPreset->clear();
     if (m_presets->getPresets(extension, presetList)) {
-        qSort(presetList);  // Sort the presets by the order in the xml file.
+        std::sort(presetList.begin(), presetList.end());  // Sort the presets by the order in the xml file.
         foreach (Preset preset, presetList) {
             ui->cbPreset->addItem(preset.label, preset.id);
         }
