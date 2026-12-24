--- core/backend/Install/Command/CopyLegacyAssets.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/Install/Command/CopyLegacyAssets.php
@@ -58,7 +58,7 @@ class CopyLegacyAssets extends Command
      * @param array $copyLegacyAssetPaths
      */
     public function __construct(
-        string $name = null,
+        ?string $name = null,
         string $projectDir = '',
         string $legacyDir = '',
         array  $copyLegacyAssetPaths = []
