--- libdjvu/DjVuDocument.cpp.orig	2026-12-28 08:24:43 UTC
+++ libdjvu/DjVuDocument.cpp
@@ -1146,8 +1146,8 @@ DjVuDocument::process_threqs(void)
         msg+=exc.get_cause();
         get_portcaster()->notify_error(this, msg);
 	       // Switch this request to the "decoding" mode
+	req->thumb_file=0;
         req->image_file=get_djvu_file(req->page_num);
-        req->thumb_file=0;
         req->data_pool->set_eof();
         remove=true;
       } G_ENDCATCH;
