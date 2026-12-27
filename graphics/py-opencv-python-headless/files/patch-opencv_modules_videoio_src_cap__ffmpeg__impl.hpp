-- Fix build against FFmpeg 7+ (libavcodec 63+) where AVCodec.supported_framerates
-- was removed.  The supported-framerate adjustment is only available before
-- libavcodec 63, so guard the entire block with a version macro.

--- opencv/modules/videoio/src/cap_ffmpeg_impl.hpp.orig	2026-12-18 07:41:51 UTC
+++ opencv/modules/videoio/src/cap_ffmpeg_impl.hpp
@@ -2627,6 +2627,7 @@ static AVCodecContext * icv_configure_video_stream_FFM
     c->time_base.den = frame_rate;
     c->time_base.num = frame_rate_base;
     /* adjust time base for supported framerates */
+#if LIBAVCODEC_VERSION_MAJOR < 63
     if(codec && codec->supported_framerates){
         const AVRational *p= codec->supported_framerates;
         AVRational req = {frame_rate, frame_rate_base};
@@ -2650,6 +2651,7 @@ static AVCodecContext * icv_configure_video_stream_FFM
         c->time_base.den= best->num;
         c->time_base.num= best->den;
     }
+#endif
 
     c->gop_size = 12; /* emit one intra frame every twelve frames at most */
     c->pix_fmt = pixel_format;
