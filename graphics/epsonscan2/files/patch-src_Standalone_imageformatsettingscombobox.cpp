--- src/Standalone/imageformatsettingscombobox.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/imageformatsettingscombobox.cpp
@@ -64,7 +64,7 @@ void ImageFormatSettingsCombobox::add_item(ImageFormat
         }else if(img_format_list[i] == ImageFormatOFD){
             this->insertItem(i, "OFD", ImageFormatOFD);
             i++;
-        }else if(img_format_list[i] == OPTIONS){
+        }else if(img_format_list[i] == (ImageFormat)OPTIONS){
             break;
         }
     }
