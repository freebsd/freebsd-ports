--- src/Standalone/networkdeviceselectdialog.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/networkdeviceselectdialog.cpp
@@ -211,7 +211,7 @@ bool NetworkDeviceSelectDialog::UpdateNetworkSettingFi
         //epsonWork作業ディレクトリが存在しなければ作成する
         QDir tmpdir("/tmp");
         if (!tmpdir.exists(work_path.c_str())) tmpdir.mkdir(work_path.c_str());*/
-#endif*/
+#endif
        std::string work_path = ES_CMN_FUNCS::PATH::ES_GetWorkTempPath();
        //epsonWork作業ディレクトリが存在しなければ作成する
        QDir tmpdir("/tmp");
