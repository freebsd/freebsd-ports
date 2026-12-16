--- vita3k/codec/src/aac.cpp.orig	2026-11-24 15:09:49 UTC
+++ vita3k/codec/src/aac.cpp
@@ -24,8 +24,6 @@ extern "C" {
 #include <libavformat/avformat.h>
 #include <libavutil/opt.h>
 #include <libswresample/swresample.h>
-
-#include <libavcodec/codec_internal.h>
 }
 
 #include <util/log.h>
@@ -77,25 +75,29 @@ bool AacDecoderState::send(const uint8_t *data, uint32
     packet->data = const_cast<uint8_t *>(data);
     packet->size = size;
 
-    av_frame_unref(frame);
-
-    const FFCodec *ff_codec = ffcodec(codec);
-    int got_frame;
-    int len = ff_codec->cb.decode(context, frame, &got_frame, packet);
-    assert(got_frame);
-
+    int err = avcodec_send_packet(context, packet);
     av_packet_free(&packet);
-    if (len < 0) {
-        LOG_WARN("Error sending Aac packet: {}.", codec_error_name(len));
+    if (err < 0) {
+        LOG_WARN("Error sending Aac packet: {}.", codec_error_name(err));
         return false;
     }
 
-    es_size_used = static_cast<uint32_t>(len);
+    // The whole window is handed to the decoder. Frames it does not decode right away stay in
+    // its internal queue for later receive() calls, so the stream advances by the full size.
+    es_size_used = size;
 
     return true;
 }
 
 bool AacDecoderState::receive(uint8_t *data, DecoderSize *size) {
+    av_frame_unref(frame);
+
+    int err = avcodec_receive_frame(context, frame);
+    if (err < 0) {
+        LOG_WARN("Error receiving Aac frame: {}.", codec_error_name(err));
+        return false;
+    }
+
     assert(frame->format == AV_SAMPLE_FMT_FLTP);
 
     if (data) {
