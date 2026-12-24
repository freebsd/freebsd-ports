--- avidemux_plugins/ADM_audioEncoders/pcm/audioencoder_pcm.cpp.orig	2022-09-17 13:59:17 UTC
+++ avidemux_plugins/ADM_audioEncoders/pcm/audioencoder_pcm.cpp
@@ -164,7 +164,11 @@
 
   // Do in place replace
   dither16(_ordered,_chunk,channels);
+#ifdef ADM_BIG_ENDIAN
+  if(wavheader.encoding != WAV_PCM)
+#else
   if(wavheader.encoding == WAV_PCM)
+#endif
     memcpy(dest,_ordered,_chunk*2);
   else
   {
