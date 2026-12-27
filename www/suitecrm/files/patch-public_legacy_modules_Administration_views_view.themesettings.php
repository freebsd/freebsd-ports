--- public/legacy/modules/Administration/views/view.themesettings.php.orig	2026-12-18 13:55:35 UTC
+++ public/legacy/modules/Administration/views/view.themesettings.php
@@ -88,7 +88,7 @@ class AdministrationViewThemesettings extends SugarVie
             $configurator->handleOverride();
         }
 
-        if ($_REQUEST['button'] === 'Save'){
+        if (($_REQUEST['button'] ?? '') === 'Save'){
             require_once "include/portability/Services/Cache/CacheManager.php";
             (new CacheManager())->markAsNeedsUpdate('app-metadata-theme-images');
         }
