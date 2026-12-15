--- avidemux_plugins/ADM_audioEncoders/faac/audioencoder_faac.cpp.orig	2026-12-15 02:16:21 UTC
+++ avidemux_plugins/ADM_audioEncoders/faac/audioencoder_faac.cpp
@@ -24,7 +24,11 @@
 #include "audioencoder.h"
 #include "audioencoderInternal.h"
 
+// Workaround for faac >= 2.0 faac_encoder type conflict
+#define faac_encoder libfaac_encoder
 #include "faac.h"
+#undef faac_encoder
+
 #include "audioencoder_faac.h"
 
 #include "faac_encoder_desc.cpp"
@@ -100,7 +104,14 @@ AUDMEncoder_Faac::~AUDMEncoder_Faac()
 AUDMEncoder_Faac::~AUDMEncoder_Faac()
 {
     if(_handle)
+#if defined(FAAC_VERSION_MAJOR)
+    {
+        libfaac_encoder *enc = static_cast<libfaac_encoder *>(_handle);
+        faac_encoder_close(&enc);
+    }
+#else
         faacEncClose(_handle);
+#endif
     _handle=NULL;
     if(ordered) delete [] ordered;
     ordered=NULL;
@@ -116,11 +127,72 @@ unsigned long int samples_input, max_bytes_output;
 bool AUDMEncoder_Faac::initialize(void)
 {
 unsigned long int samples_input, max_bytes_output;
+#if !defined(FAAC_VERSION_MAJOR)
 faacEncConfigurationPtr cfg;
+#endif
 int ret=0;
 int channels=wavheader.channels;
 
+#if defined(FAAC_VERSION_MAJOR)
+    faac_params params;
+    faac_encoder_info info;
+    faac_library_info libinfo;
+    libfaac_encoder *enc = NULL;
+    faac_status status;
+
     printf("[FAAC] Incoming Fq :%u\n",wavheader.frequency);
+    if((status = faac_params_init(&params, sizeof(params))) < 0)
+    {
+        printf("[FAAC] Cannot init params (%s)\n", faac_strerror(status));
+        return 0;
+    }
+
+    params.sample_rate = wavheader.frequency;
+    params.channels = channels;
+    params.object_type = FAAC_OBJ_LC;
+    params.stereo_mode = FAAC_STEREO_LR;
+    params.flags = 0;
+    params.bit_rate = _config.bitrate * 1000;
+    params.bandwidth = 0;
+    params.stream_format = FAAC_STREAM_RAW;
+    params.input_format = FAAC_INPUT_FLOAT;
+    params.channel_layout = FAAC_LAYOUT_AAC;
+
+    if((status = faac_encoder_open(&params, &enc)) < 0)
+    {
+        printf("[FAAC] Cannot open faac with fq=%" PRIu32" chan=%" PRIu32" br=%" PRIu32" (%s)\n",
+               wavheader.frequency, channels, _config.bitrate, faac_strerror(status));
+        return 0;
+    }
+    _handle = enc;
+
+    memset(&info, 0, sizeof(info));
+    info.struct_size = sizeof(info);
+    if((status = faac_encoder_get_info(enc, &info)) < 0)
+    {
+        printf("[FAAC] Cannot get encoder info (%s)\n", faac_strerror(status));
+        return 0;
+    }
+    samples_input = (unsigned long)info.frame_samples * channels;
+    max_bytes_output = info.max_output_bytes;
+    printf(" [FAAC] Sample input:%" PRIu32", max byte output%" PRIu32" \n",(uint32_t)samples_input,(uint32_t)max_bytes_output);
+
+    const uint8_t *data = NULL;
+    uint32_t size = 0;
+    if((status = faac_encoder_asc(enc, &data, &size)) < 0)
+    {
+        printf("[FAAC] GetDecoderSpecific info failed (%s)\n", faac_strerror(status));
+        return 0;
+    }
+    _extraSize = size;
+    _extraData = new uint8_t[size];
+    memcpy(_extraData, data, size);
+
+    memset(&libinfo, 0, sizeof(libinfo));
+    libinfo.struct_size = sizeof(libinfo);
+    faac_get_library_info(&libinfo);
+#else
+    printf("[FAAC] Incoming Fq :%u\n",wavheader.frequency);
      _handle = faacEncOpen(wavheader.frequency,
                                  channels,
                                  &samples_input,
@@ -160,6 +232,7 @@ int channels=wavheader.channels;
      _extraSize=size;
      _extraData=new uint8_t[size];
      memcpy(_extraData,data,size);
+#endif
 
     // update
      wavheader.byterate=(_config.bitrate*1000)/8;
@@ -172,15 +245,20 @@ int channels=wavheader.channels;
 
     ordered=new float[_chunk];
     printf("[Faac] Initialized :\n");
-    
+
+#if defined(FAAC_VERSION_MAJOR)
+    printf("[Faac]Version        : %s\n", libinfo.version ? libinfo.version : "unknown");
+    printf("[Faac]Bitrate        : %" PRIu32"\n", info.bit_rate);
+    printf("[Faac]Sample output  : %" PRIu32"\n", _chunk / channels);
+#else
     printf("[Faac]Version        : %s\n",cfg->name);
     printf("[Faac]Bitrate        : %" PRIu32"\n",(uint32_t)cfg->bitRate);
     printf("[Faac]Mpeg2 (1)/4(0) : %u\n",cfg->mpegVersion);
     printf("[Faac]Use lfe      ) : %u\n",cfg->useLfe);
     printf("[Faac]Sample output  : %" PRIu32"\n",_chunk / channels);
     printf("[Faac]Bitrate        : %lu\n",cfg->bitRate*channels);
+#endif
 
-    
     return 1;
 }
 /**
@@ -223,12 +301,14 @@ uint8_t AUDMEncoder_Faac::refillBuffer(int minimum)
       else continue;
     } else
     {
+#if !defined(FAAC_VERSION_MAJOR)
       float *s=&(tmpbuffer[tmptail]);
       for(int i=0;i<nb;i++)
       {
         *s=*s*32767.;
         s++;
       }
+#endif
       tmptail+=nb;
     }
   }
@@ -252,7 +332,22 @@ _again:
         }
         ADM_assert(tmptail>=tmphead);
         reorder(&(tmpbuffer[tmphead]),ordered,*samples,_incoming->getChannelMapping(),outputChannelMapping);
+#if defined(FAAC_VERSION_MAJOR)
+        {
+          uint32_t bytes_written = 0;
+          faac_status status = faac_encoder_encode(static_cast<libfaac_encoder *>(_handle),
+                                                   ordered, _chunk, dest, FA_BUFFER_SIZE,
+                                                   &bytes_written);
+          if(status < 0)
+          {
+            *samples = 0;
+            return 0;
+          }
+          *len = bytes_written;
+        }
+#else
         *len = faacEncEncode(_handle, (int32_t *)ordered, _chunk, dest, FA_BUFFER_SIZE);
+#endif
         if(!*len) 
         {
           count++;
