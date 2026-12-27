--- core/backend/Security/Session/LegacyBridgeSessionStorageFactory.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/Security/Session/LegacyBridgeSessionStorageFactory.php
@@ -43,8 +43,8 @@ class LegacyBridgeSessionStorageFactory implements Ses
 
     public function __construct(
         DefaultLegacyHandler                   $legacyHandler,
-        AbstractProxy|\SessionHandlerInterface $handler = null,
-        MetadataBag                            $metaBag = null,
+        AbstractProxy|\SessionHandlerInterface|null $handler = null,
+        ?MetadataBag                            $metaBag = null,
         bool                                   $secure = false
     )
     {
