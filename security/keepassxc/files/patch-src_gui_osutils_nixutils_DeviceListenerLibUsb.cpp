--- src/gui/osutils/nixutils/DeviceListenerLibUsb.cpp.orig	2026-10-21 20:21:09 UTC
+++ src/gui/osutils/nixutils/DeviceListenerLibUsb.cpp
@@ -97,7 +97,7 @@ DeviceListenerLibUsb::registerHotplugCallback(bool arr
         // Avoid race conditions
         m_usbEvents.waitForFinished();
     }
-    if (handle > 0) {
+    if (handle != 0) {
         m_callbackHandles.insert(handle);
         if (!m_usbEvents.isRunning()) {
             m_completed = false;
@@ -113,7 +113,7 @@ void DeviceListenerLibUsb::deregisterHotplugCallback(H
         return;
     }
 #ifdef Q_OS_FREEBSD
-    auto* handleNative = reinterpret_cast<libusb_hotplug_callback_handle>(handle);
+    auto handleNative = *reinterpret_cast<libusb_hotplug_callback_handle*>(&handle);
 #else
     auto handleNative = static_cast<libusb_hotplug_callback_handle>(handle);
 #endif
@@ -122,6 +122,7 @@ void DeviceListenerLibUsb::deregisterHotplugCallback(H
 
     if (m_callbackHandles.isEmpty() && m_usbEvents.isRunning()) {
         m_completed = true;
+        libusb_interrupt_event_handler(static_cast<libusb_context*>(m_ctx));
         m_usbEvents.waitForFinished();
     }
 }
