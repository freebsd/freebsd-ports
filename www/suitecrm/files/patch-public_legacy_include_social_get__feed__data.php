--- public/legacy/include/social/get_feed_data.php.orig	2026-12-18 13:55:35 UTC
+++ public/legacy/include/social/get_feed_data.php
@@ -251,7 +251,7 @@ if ($facebook_enabled) {
         if (function_exists('com_create_guid')) {
             return com_create_guid();
         }
-        mt_srand((double)microtime() * 10000); //optional for php 4.2.0 and up.
+        mt_srand((float)microtime() * 10000); //optional for php 4.2.0 and up.
         $charid = strtoupper(md5(uniqid(mt_rand(), true)));
         $hyphen = chr(45);
         $uuid = chr(123)
