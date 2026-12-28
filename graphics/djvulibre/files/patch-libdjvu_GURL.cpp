--- libdjvu/GURL.cpp.orig	2026-12-28 08:29:25 UTC
+++ libdjvu/GURL.cpp
@@ -317,7 +317,7 @@ GURL::beautify_path(GUTF8String xurl)
   }
 #endif
   // Process /../
-  while((ptr=strstr(start, "/../")))
+  while((ptr=strstr(start, "/../")) && (ptr > start))
   {
     for(char * ptr1=ptr-1;(ptr1>=start);ptr1--)
     {
