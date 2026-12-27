--- core/backend/Engine/LegacyHandler/LegacyHandler.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/Engine/LegacyHandler/LegacyHandler.php
@@ -292,7 +292,7 @@ abstract class LegacyHandler
      * @param string $module
      * @param string|null $record
      */
-    protected function initController(string $module, string $record = null): void
+    protected function initController(string $module, ?string $record = null): void
     {
         global $app;
 
