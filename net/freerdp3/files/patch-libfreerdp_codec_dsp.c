Add support for faac 3.x. faac 2.x was short-lived, so compatibility
with these versions was not considered.

AI-assisted: Gemini 4 Neon

--- libfreerdp/codec/dsp.c.orig	2026-12-01 18:07:44 UTC
+++ libfreerdp/codec/dsp.c
@@ -117,7 +117,11 @@ struct S_FREERDP_DSP_CONTEXT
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
@@ -736,6 +740,18 @@ static BOOL freerdp_dsp_encode_faac(FREERDP_DSP_CONTEX
 			const size_t outLen = Stream_GetRemainingCapacity(out);
 			if ((outLen > UINT_MAX) || (context->faacInputSamples > UINT_MAX))
 				return FALSE;
+#if defined(FAAC_VERSION_MAJOR)
+			uint32_t bytes_written = 0;
+			const faac_status status =
+			    faac_encoder_encode(context->faac, Stream_Buffer(context->common.buffer),
+			                        WINPR_ASSERTING_INT_CAST(uint32_t, context->faacInputSamples),
+			                        Stream_Pointer(out), WINPR_ASSERTING_INT_CAST(uint32_t, outLen),
+			                        &bytes_written);
+			if (status < 0)
+				return FALSE;
+			if (bytes_written > 0)
+				Stream_Seek(out, bytes_written);
+#else
 			const int rc =
 			    faacEncEncode(context->faac, Stream_BufferAs(context->common.buffer, int32_t),
 			                  WINPR_ASSERTING_INT_CAST(unsigned int, context->faacInputSamples),
@@ -744,6 +760,7 @@ static BOOL freerdp_dsp_encode_faac(FREERDP_DSP_CONTEX
 				return FALSE;
 			if (rc > 0)
 				Stream_Seek(out, (size_t)rc);
+#endif
 			Stream_ResetPosition(context->common.buffer);
 		}
 	}
@@ -1497,7 +1514,11 @@ void freerdp_dsp_context_free(FREERDP_DSP_CONTEXT* con
 #if defined(WITH_FAAC)
 
 		if (context->faac)
-			faacEncClose(context->faac);
+#if defined(FAAC_VERSION_MAJOR)
+			faac_encoder_close(&context->faac);
+#else
+			faacEncClose(context->faac);
+#endif
 
 #endif
 #if defined(WITH_SOXR)
@@ -1896,6 +1917,39 @@ BOOL freerdp_dsp_context_reset(FREERDP_DSP_CONTEXT* WI
 
 	if (context->common.encoder)
 	{
+#if defined(FAAC_VERSION_MAJOR)
+		faac_params params;
+		faac_encoder_info info = WINPR_C_ARRAY_INIT;
+
+		if (targetFormat->wBitsPerSample != 16)
+			return FALSE;
+
+		if (context->faac)
+			faac_encoder_close(&context->faac);
+
+		if (faac_params_init(&params, sizeof(params)) < 0)
+			return FALSE;
+
+		params.sample_rate = targetFormat->nSamplesPerSec;
+		params.channels = targetFormat->nChannels;
+		params.input_format = FAAC_INPUT_16BIT;
+		params.stream_format = FAAC_STREAM_RAW;
+		params.flags = FAAC_FLAG_TNS;
+		params.bandwidth = targetFormat->nAvgBytesPerSec;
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
 		faacEncConfigurationPtr cfg = nullptr;
 
 		if (targetFormat->wBitsPerSample != 16)
@@ -1919,6 +1973,7 @@ BOOL freerdp_dsp_context_reset(FREERDP_DSP_CONTEXT* WI
 		const int rc = faacEncSetConfiguration(context->faac, cfg);
 		if (rc <= 0)
 			return FALSE;
+#endif
 	}
 
 #endif
