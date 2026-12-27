--- src/Controller/Src/FileFormat/FFManager.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Controller/Src/FileFormat/FFManager.cpp
@@ -180,6 +180,9 @@ namespace epsonscan
                 case kSDIImageFormatTIFF:
                     return kFKWriterTypeTiff;
                     
+	        case kSDIImageFormatRaw:
+		case kSDIImageFormatColorJpegMonoPNM:
+		    break;
                 case kSDIImageFormatJPEG:
                 return kFKWriterTypeJpeg;
 
