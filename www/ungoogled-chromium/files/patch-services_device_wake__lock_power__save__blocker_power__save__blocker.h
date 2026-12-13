--- services/device/wake_lock/power_save_blocker/power_save_blocker.h.orig	2026-12-02 00:03:02 UTC
+++ services/device/wake_lock/power_save_blocker/power_save_blocker.h
@@ -20,7 +20,7 @@
 #include "ui/android/view_android.h"
 #endif  // BUILDFLAG(IS_ANDROID)
 
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
 namespace dbus {
 class Bus;
 }
@@ -59,7 +59,7 @@ class PowerSaveBlocker {
   void InitWithoutContext();
 #endif
 
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
   // Makes PowerSaveBlockers created afterwards use `bus` instead of the shared
   // session bus. Pass nullptr to restore the default.
   static void SetBusForTesting(scoped_refptr<dbus::Bus> bus);
