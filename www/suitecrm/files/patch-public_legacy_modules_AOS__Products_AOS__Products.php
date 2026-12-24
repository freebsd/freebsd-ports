--- public/legacy/modules/AOS_Products/AOS_Products.php.orig	2026-12-18 13:55:35 UTC
+++ public/legacy/modules/AOS_Products/AOS_Products.php
@@ -44,7 +44,7 @@ class AOS_Products extends AOS_Products_sugar
         if (function_exists('com_create_guid')) {
             return com_create_guid();
         }
-        mt_srand((double)microtime()*10000);//optional for php 4.2.0 and up.
+        mt_srand((float)microtime()*10000);//optional for php 4.2.0 and up.
         $charid = strtoupper(md5(uniqid(mt_rand(), true)));
         $hyphen = chr(45);// "-"
         $uuid = substr($charid, 0, 8).$hyphen
