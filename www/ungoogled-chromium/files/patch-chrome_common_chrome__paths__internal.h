--- chrome/common/chrome_paths_internal.h.orig	2026-12-02 00:03:02 UTC
+++ chrome/common/chrome_paths_internal.h
@@ -65,7 +65,7 @@ bool GetUserDocumentsDirectory(base::FilePath* result)
 // Get the path to the user's documents directory.
 bool GetUserDocumentsDirectory(base::FilePath* result);
 
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
 // Gets the path to a safe default download directory for a user.
 bool GetUserDownloadsDirectorySafe(base::FilePath* result);
 #endif
