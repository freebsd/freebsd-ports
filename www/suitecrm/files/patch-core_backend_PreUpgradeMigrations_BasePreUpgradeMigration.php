--- core/backend/PreUpgradeMigrations/BasePreUpgradeMigration.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/PreUpgradeMigrations/BasePreUpgradeMigration.php
@@ -51,7 +51,7 @@ abstract class BasePreUpgradeMigration implements Cont
 
     protected $upgradeLogger;
 
-    public function setContainer(ContainerInterface $container = null): void
+    public function setContainer(?ContainerInterface $container = null): void
     {
         $this->container = $container;
     }
