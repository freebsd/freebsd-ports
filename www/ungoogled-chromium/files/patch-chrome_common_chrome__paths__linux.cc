--- chrome/common/chrome_paths_linux.cc.orig	2026-12-02 00:03:02 UTC
+++ chrome/common/chrome_paths_linux.cc
@@ -96,7 +96,7 @@ bool GetDefaultUserDataDirectory(base::FilePath* resul
 #elif BUILDFLAG(GOOGLE_CHROME_BRANDING)
   std::string data_dir_basename = "google-chrome";
 #else
-  std::string data_dir_basename = "chromium";
+  std::string data_dir_basename = "ungoogled-chromium";
 #endif
   // LINT.ThenChange(//chrome/installer/linux/snap/build.py:ConfigDirName)
   *result = config_dir.Append(data_dir_basename + GetChannelSuffixForDataDir());
