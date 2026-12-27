--- src/Controller/Src/Finder/UsbFinder.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Controller/Src/Finder/UsbFinder.cpp
@@ -4,7 +4,11 @@ extern "C" {                    // needed until libude
 #include "ModelInfo.hpp"
 #include "Utility.hpp"
 extern "C" {                    // needed until libudev-150
+#if __FreeBSD__
+#include <libusb.h>
+#else
 #include <libusb-1.0/libusb.h>
+#endif
 }
 #include <list>
 #include <iostream>
