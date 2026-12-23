--- chrome/browser/extensions/api/image_writer_private/removable_storage_provider.cc.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/extensions/api/image_writer_private/removable_storage_provider.cc
@@ -11,6 +11,8 @@
 #include "build/build_config.h"
 #include "content/public/browser/browser_thread.h"
 
+#include "base/notimplemented.h"
+
 #if BUILDFLAG(IS_ANDROID)
 #include "chrome/browser/extensions/api/image_writer_private/removable_storage_provider_android.h"
 #endif
@@ -25,6 +27,7 @@ static base::LazyInstance<scoped_refptr<StorageDeviceL
 // https://code.google.com/p/chromium/issues/detail?id=284898
 
 void RemovableStorageProvider::GetAllDevices(DeviceListReadyCallback callback) {
+#if !BUILDFLAG(IS_BSD)
   CHECK_CURRENTLY_ON(content::BrowserThread::UI, base::NotFatalUntil::M161);
   if (g_test_device_list.Get().get() != nullptr) {
     base::SingleThreadTaskRunner::GetCurrentDefault()->PostTask(
@@ -42,6 +45,9 @@ void RemovableStorageProvider::GetAllDevices(DeviceLis
        base::TaskShutdownBehavior::SKIP_ON_SHUTDOWN},
       base::BindOnce(&RemovableStorageProvider::PopulateDeviceList),
       std::move(callback));
+#endif
+#else
+  NOTIMPLEMENTED();
 #endif
 }
 
