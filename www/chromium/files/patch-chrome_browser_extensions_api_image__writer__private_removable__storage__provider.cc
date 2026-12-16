--- chrome/browser/extensions/api/image_writer_private/removable_storage_provider.cc.orig	2026-12-02 00:03:02 UTC
+++ chrome/browser/extensions/api/image_writer_private/removable_storage_provider.cc
@@ -15,6 +15,8 @@
 #include "chrome/browser/extensions/api/image_writer_private/removable_storage_provider_android.h"
 #endif
 
+#include "base/notimplemented.h"
+
 namespace extensions {
 
 // A device list to be returned when testing.
@@ -26,6 +28,7 @@ void RemovableStorageProvider::GetAllDevices(DeviceLis
 
 void RemovableStorageProvider::GetAllDevices(DeviceListReadyCallback callback) {
   CHECK_CURRENTLY_ON(content::BrowserThread::UI, base::NotFatalUntil::M161);
+#if !BUILDFLAG(IS_BSD)
   if (g_test_device_list.Get().get() != nullptr) {
     base::SingleThreadTaskRunner::GetCurrentDefault()->PostTask(
         FROM_HERE,
@@ -42,6 +45,9 @@ void RemovableStorageProvider::GetAllDevices(DeviceLis
        base::TaskShutdownBehavior::SKIP_ON_SHUTDOWN},
       base::BindOnce(&RemovableStorageProvider::PopulateDeviceList),
       std::move(callback));
+#endif
+#else
+  NOTIMPLEMENTED();
 #endif
 }
 
