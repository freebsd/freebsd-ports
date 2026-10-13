--- config/modules/nas_audio.mak	2026-09-29 16:51:46 UTC
+++ config/modules/nas_audio.mak
@@ -44,6 +44,7 @@ AUDIO_INCLUDES += -I$(NAS_INCLUDE)
 
 AUDIO_DEFINES += -DSUPPORT_NAS
 AUDIO_INCLUDES += -I$(NAS_INCLUDE)
-MODULE_LIBS += -L$(NAS_LIB) -laudio -L$(X11_LIB) -lX11 -lXt
+# Festival does not use NAS itself -- speech_tools' libestbase does
+#MODULE_LIBS += -L$(NAS_LIB) -laudio -L$(X11_LIB) -lX11 -lXt
 
 
