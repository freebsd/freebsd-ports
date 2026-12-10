--- gpu/command_buffer/service/gles2_cmd_decoder.cc.orig	2026-11-30 23:13:45 UTC
+++ gpu/command_buffer/service/gles2_cmd_decoder.cc
@@ -3086,7 +3086,7 @@ std::unique_ptr<GLES2Decoder> GLES2Decoder::Create(
   }
 
 // Allow linux to run fuzzers.
-#if BUILDFLAG(ENABLE_VALIDATING_COMMAND_DECODER) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(ENABLE_VALIDATING_COMMAND_DECODER) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   return std::make_unique<GLES2DecoderImpl>(client, command_buffer_service,
                                             outputter, group);
 #else
