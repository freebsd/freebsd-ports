--- core/backend/Migrations/BaseMigration.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/Migrations/BaseMigration.php
@@ -44,7 +44,7 @@ abstract class BaseMigration extends AbstractMigration
      */
     protected $upgradeLogger;
 
-    public function setContainer(ContainerInterface $container = null): void
+    public function setContainer(?ContainerInterface $container = null): void
     {
         $this->container = $container;
     }
