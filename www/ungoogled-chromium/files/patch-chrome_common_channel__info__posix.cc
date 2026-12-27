--- chrome/common/channel_info_posix.cc.orig	2026-12-02 00:03:02 UTC
+++ chrome/common/channel_info_posix.cc
@@ -94,7 +94,7 @@ std::string GetChannelSuffixForDataDir() {
 }
 // LINT.ThenChange(//chrome/installer/linux/snap/build.py:ConfigDirName)
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 std::string GetChannelSuffixForExtraFlagsEnvVarName() {
 #if BUILDFLAG(GOOGLE_CHROME_BRANDING)
   const auto channel_state = GetChannelImpl();
@@ -119,7 +119,7 @@ std::string GetChannelSuffixForExtraFlagsEnvVarName() 
 }
 #endif  // BUILDFLAG(IS_LINUX)
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 std::string GetDesktopName(base::Environment* env) {
   return version_info::nix::GetDesktopName(*env);
 }
