--- public/legacy/include/Sugar_Smarty.php.orig	2026-12-18 13:55:35 UTC
+++ public/legacy/include/Sugar_Smarty.php
@@ -77,6 +77,7 @@ class Sugar_Smarty extends Smarty
         $this->registerPlugin("modifier", "array_values", "array_values");
         $this->registerPlugin("modifier", "max", "max");
         $this->registerPlugin("modifier", "key", "key");
+        $this->registerPlugin("modifier", "file_exists", "file_exists");
 
         if (!file_exists(SUGAR_SMARTY_DIR)) {
             mkdir_recursive(SUGAR_SMARTY_DIR, true);
