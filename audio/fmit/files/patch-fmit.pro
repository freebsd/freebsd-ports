--- fmit.pro.orig	2026-11-19 17:06:25 UTC
+++ fmit.pro
@@ -94,7 +94,6 @@ CONFIG(acs_oss) {
     message(Audio Capture System: Request OSS support)
     DEFINES += CAPTURE_OSS
     SOURCES += src/CaptureThreadImplOSS.cpp
-    LIBS += -lasound
 }
 
 # FFTW -------------------------------------------------------------------------
