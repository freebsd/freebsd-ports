--- avidemux/common/ADM_audioCodec/src/ADM_audiocodec.cpp.orig	2022-09-17 13:59:17 UTC
+++ avidemux/common/ADM_audioCodec/src/ADM_audiocodec.cpp
@@ -40,11 +40,7 @@
                     break;
         case WAV_PCM:
                     ADM_info("[audioCodec] Audio codec:  WAV\n");
-#ifdef ADM_BIG_ENDIAN
-                    out= (ADM_Audiocodec *)new ADM_AudiocodecWavSwapped(fourcc,*info);
-#else
                     out= (ADM_Audiocodec *)new ADM_AudiocodecWav(fourcc,*info);
-#endif
                     break;
         case WAV_8BITS:
                     ADM_info("[audioCodec] 8 BIts pseudo codec\n");
@@ -56,11 +52,7 @@
                     break;
         case WAV_LPCM:
                     ADM_info("[audioCodec] Audio codec:  LPCM swapped\n");
-#ifndef ADM_BIG_ENDIAN
                     out= (ADM_Audiocodec *)new ADM_AudiocodecWavSwapped(fourcc,*info);
-#else
-                    out= (ADM_Audiocodec *)new ADM_AudiocodecWav(fourcc,*info);
-#endif
                     break;
         default:
                     out= ADM_ad_searchCodec(fourcc,info,extra,extraData);
