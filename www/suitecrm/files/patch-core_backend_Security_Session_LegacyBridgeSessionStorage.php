--- core/backend/Security/Session/LegacyBridgeSessionStorage.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/Security/Session/LegacyBridgeSessionStorage.php
@@ -39,8 +39,8 @@ class LegacyBridgeSessionStorage extends PhpBridgeSess
 
     public function __construct(
         DefaultLegacyHandler $legacyHandler,
-        AbstractProxy|\SessionHandlerInterface $handler = null,
-        MetadataBag $metaBag = null
+        AbstractProxy|\SessionHandlerInterface|null $handler = null,
+        ?MetadataBag $metaBag = null
     )
     {
         parent::__construct($handler, $metaBag);
@@ -105,7 +105,7 @@ class LegacyBridgeSessionStorage extends PhpBridgeSess
         $this->legacyHandler->close();
     }
 
-    public function regenerate(bool $destroy = false, int $lifetime = null): bool
+    public function regenerate(bool $destroy = false, ?int $lifetime = null): bool
     {
         $this->legacyHandler->init();
 
