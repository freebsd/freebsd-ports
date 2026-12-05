--- src/Standalone/initdeviceselectcombobox.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/initdeviceselectcombobox.cpp
@@ -71,7 +71,7 @@ void InitDeviceSelectCombobox::add_manu_ip()
         int i = this->count();
         int dev_index = DeviceList::device_list.size();
         while(i <= list_size){
-            this->CreateDisplayName("Network Scanner", device->ipAddress, i, dev_index); //TBD
+            this->CreateDisplayName((char *)"Network Scanner", device->ipAddress, i, dev_index); //TBD
             ++device;
             i++;
             dev_index++;
