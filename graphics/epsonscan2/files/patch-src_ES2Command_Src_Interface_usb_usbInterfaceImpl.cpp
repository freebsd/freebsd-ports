--- src/ES2Command/Src/Interface/usb/usbInterfaceImpl.cpp.orig	2026-11-13 08:55:15 UTC
+++ src/ES2Command/Src/Interface/usb/usbInterfaceImpl.cpp
@@ -20,7 +20,8 @@ USBInterfaceImpl::USBInterfaceImpl()
             throw std::runtime_error("unable to initialise USB support");
         }
 
-        libusb_set_debug(sm_ctx, 3);
+        // XXX this cannot be left enabled as the debug messages go to stdout which is where the scan image data goes
+        // libusb_set_debug(sm_ctx, 3);
     }
     ++sm_nConnectionCount;
 }
