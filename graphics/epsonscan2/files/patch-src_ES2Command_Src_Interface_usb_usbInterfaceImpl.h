--- src/ES2Command/Src/Interface/usb/usbInterfaceImpl.h.orig	2026-11-13 08:55:15 UTC
+++ src/ES2Command/Src/Interface/usb/usbInterfaceImpl.h
@@ -1,6 +1,10 @@
 #pragma once
 
+#if __FreeBSD__
+#include <libusb.h>
+#else
 #include <libusb-1.0/libusb.h>
+#endif
 #include "../interfaceImpl.h"
 #include "../interface.h"
 #include "CommonUtility/ESCommonTypedef.h"
