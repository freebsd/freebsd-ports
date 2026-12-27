--- src/ngx_http_video_thumbextractor_module_utils.c.orig	2023-01-29 20:32:39 UTC
+++ src/ngx_http_video_thumbextractor_module_utils.c
@@ -240,7 +240,6 @@ exit:
 
     // Close the codec
     if (pCodecCtx != NULL) {
-        avcodec_close(pCodecCtx);
         avcodec_free_context(&pCodecCtx);
     }
 
@@ -455,7 +454,15 @@ int setup_filters(ngx_http_video_thumbextractor_thumb_
     if (rotate) {
         rotate_value = ngx_atoi((u_char *) rotate->value, ngx_strlen(rotate->value));
     } else {
+#if LIBAVCODEC_VERSION_INT >= AV_VERSION_INT(60, 30, 100)
+        const AVPacketSideData *side_data = av_packet_side_data_get(
+                pFormatCtx->streams[videoStream]->codecpar->coded_side_data,
+                pFormatCtx->streams[videoStream]->codecpar->nb_coded_side_data,
+                AV_PKT_DATA_DISPLAYMATRIX);
+        const int32_t *displaymatrix = side_data ? (const int32_t *) side_data->data : NULL;
+#else
         int32_t *displaymatrix = (int32_t *) av_stream_get_side_data(pFormatCtx->streams[videoStream], AV_PKT_DATA_DISPLAYMATRIX, NULL);
+#endif
         if (displaymatrix) {
             rotate_value = -1 * av_display_rotation_get(displaymatrix);
         }
