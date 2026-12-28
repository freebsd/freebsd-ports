--- libdjvu/DjVuMessageLite.cpp.orig	2026-12-28 08:27:27 UTC
+++ libdjvu/DjVuMessageLite.cpp
@@ -357,8 +357,13 @@ DjVuMessageLite::InsertArg( GUTF8String &message,
     {
       const int n=format_start+target.length()+1;
       const int format_end=message.search((unsigned long)'!',n);
-      if(format_end > format_start)
-      { 
+      if (format_end <= format_start) {
+	// This is insane. Not only this code makes no sense when
+	// formats in message strings are illegal, but nothing
+	// prevents a substitution to create new and possibly illegal
+	// format strings!
+	break;
+      } else {
         const int len=1+format_end-n;
         if(len && isascii(message[n-1]))
         {
