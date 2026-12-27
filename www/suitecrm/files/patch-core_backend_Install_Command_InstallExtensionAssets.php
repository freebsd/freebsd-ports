--- core/backend/Install/Command/InstallExtensionAssets.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/Install/Command/InstallExtensionAssets.php
@@ -47,7 +47,7 @@ class InstallExtensionAssets extends Command
      * @param ExtensionAssetCopyInterface $copy
      * @param string|null $name
      */
-    public function __construct(ExtensionAssetCopyInterface $copy, string $name = null)
+    public function __construct(ExtensionAssetCopyInterface $copy, ?string $name = null)
     {
         parent::__construct($name);
         $this->copy = $copy;
