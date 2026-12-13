--- chrome/browser/platform_util.h.orig	2026-12-02 00:03:02 UTC
+++ chrome/browser/platform_util.h
@@ -12,7 +12,7 @@
 #include "ui/gfx/geometry/rect.h"
 #include "ui/gfx/native_ui_types.h"
 
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
 #include <string>
 
 #include "base/memory/scoped_refptr.h"
@@ -26,7 +26,7 @@ class FilePath;
 class FilePath;
 }
 
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
 namespace dbus {
 class Bus;
 }
@@ -145,7 +145,7 @@ bool IsBrowserLockedFullscreen(const BrowserWindowInte
 bool IsBrowserLockedFullscreen(const BrowserWindowInterface* browser);
 #endif
 
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
 using RunCommandCallbackForTesting =
     base::RepeatingCallback<void(const std::string& command,
                                  const base::FilePath& working_directory,
