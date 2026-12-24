--- core/backend/Engine/Service/Extensions/ExtensionAssetCopyCacheWarmer.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/Engine/Service/Extensions/ExtensionAssetCopyCacheWarmer.php
@@ -40,7 +40,7 @@ class ExtensionAssetCopyCacheWarmer implements CacheWa
      *
      * @return string[]
      */
-    public function warmUp(string $cacheDir, string $buildDir = null): array
+    public function warmUp(string $cacheDir, ?string $buildDir = null): array
     {
         $this->assetCopy->copyAssets();
 
