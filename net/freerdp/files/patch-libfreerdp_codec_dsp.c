Add support for faac 3.x. faac 2.x was short-lived, so compatibility
with these versions was not considered.

AI-assisted: Gemini 4 Neon

--- libfreerdp/codec/dsp.c.orig	2026-02-24 11:16:05 UTC
+++ libfreerdp/codec/dsp.c
@@ -100,7 +100,11 @@ struct _FREERDP_DSP_CONTEXT
 #endif
 
 #if defined(WITH_FAAC)
+#if defined(FAAC_VERSION_MAJOR)
+	faac_encoder* faac;
+#else
 	faacEncHandle faac;
+#endif
 	unsigned long faacInputSamples;
 	unsigned long faacMaxOutputBytes;
 #endif
@@ -532,6 +536,41 @@ static BOOL freerdp_dsp_encode_faac(FREERDP_DSP_CONTEX
                                     wStream* out)
 {
 	const int16_t* inSamples = (const int16_t*)src;
+#if defined(FAAC_VERSION_MAJOR)
+	unsigned int bpp;
+	size_t totalSamples, offset = 0;
+
+	if (!context || !src || !out)
+		return FALSE;
+
+	bpp = context->format.wBitsPerSample / 8 * context->format.nChannels;
+	totalSamples = (size / bpp) * context->format.nChannels;
+
+	while (offset < totalSamples)
+	{
+		uint32_t chunk = (uint32_t)(totalSamples - offset);
+		uint32_t bytes_written = 0;
+		faac_status status;
+
+		if (chunk > context->faacInputSamples)
+			chunk = (uint32_t)context->faacInputSamples;
+
+		if (!Stream_EnsureRemainingCapacity(out, context->faacMaxOutputBytes))
+			return FALSE;
+
+		status = faac_encoder_encode(context->faac, &inSamples[offset], chunk,
+		                             Stream_Pointer(out),
+		                             (uint32_t)Stream_GetRemainingCapacity(out), &bytes_written);
+		if (status < 0)
+			return FALSE;
+		if (bytes_written > 0)
+			Stream_Seek(out, bytes_written);
+
+		offset += chunk;
+	}
+
+	return TRUE;
+#else
 	int32_t* outSamples;
 	unsigned int bpp;
 	size_t nrSamples, x;
@@ -564,6 +603,7 @@ static BOOL freerdp_dsp_encode_faac(FREERDP_DSP_CONTEX
 		Stream_Seek(out, (size_t)rc);
 
 	return TRUE;
+#endif
 }
 #endif
 
@@ -1118,7 +1158,11 @@ void freerdp_dsp_context_free(FREERDP_DSP_CONTEXT* con
 #if defined(WITH_FAAC)
 
 		if (context->faac)
+#if defined(FAAC_VERSION_MAJOR)
+			faac_encoder_close(&context->faac);
+#else
 			faacEncClose(context->faac);
+#endif
 
 #endif
 #if defined(WITH_SOXR)
@@ -1315,6 +1359,35 @@ BOOL freerdp_dsp_context_reset(FREERDP_DSP_CONTEXT* co
 
 	if (context->encoder)
 	{
+#if defined(FAAC_VERSION_MAJOR)
+		faac_params params;
+		faac_encoder_info info = { 0 };
+
+		if (context->faac)
+			faac_encoder_close(&context->faac);
+
+		if (faac_params_init(&params, sizeof(params)) < 0)
+			return FALSE;
+
+		params.sample_rate = targetFormat->nSamplesPerSec;
+		params.channels = targetFormat->nChannels;
+		params.bit_rate = 10000 * targetFormat->nChannels;
+		params.stream_format = FAAC_STREAM_ADTS;
+		params.input_format = FAAC_INPUT_16BIT;
+
+		if (faac_encoder_open(&params, &context->faac) < 0)
+			return FALSE;
+
+		info.struct_size = sizeof(info);
+		if (faac_encoder_get_info(context->faac, &info) < 0)
+		{
+			faac_encoder_close(&context->faac);
+			return FALSE;
+		}
+
+		context->faacInputSamples = (unsigned long)info.frame_samples * targetFormat->nChannels;
+		context->faacMaxOutputBytes = info.max_output_bytes;
+#else
 		faacEncConfigurationPtr cfg;
 
 		if (context->faac)
@@ -1329,6 +1402,7 @@ BOOL freerdp_dsp_context_reset(FREERDP_DSP_CONTEXT* co
 		cfg = faacEncGetCurrentConfiguration(context->faac);
 		cfg->bitRate = 10000;
 		faacEncSetConfiguration(context->faac, cfg);
+#endif
 	}
 
 #endif
