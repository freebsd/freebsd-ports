--- public/legacy/install/install_utils.php.orig	2026-12-18 13:55:35 UTC
+++ public/legacy/install/install_utils.php
@@ -2428,7 +2428,7 @@ function create_db_user_creds($numChars=10)
     //chars to select from
     $charBKT = "abcdefghijklmnpqrstuvwxyz123456789ABCDEFGHIJKLMNPQRSTUVWXYZ";
     // seed the random number generator
-    mt_srand((double)microtime()*1000000);
+    mt_srand((float)microtime()*1000000);
     $password="";
     for ($i=0;$i<$numChars;$i++) {  // loop and create password
         $password = $password . substr($charBKT, mt_rand() % strlen($charBKT), 1);
