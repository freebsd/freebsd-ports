--- public/legacy/custom/modules/Configurator/controller.php.orig	1970-01-01 00:00:00 UTC
+++ public/legacy/custom/modules/Configurator/controller.php
@@ -0,0 +1,22 @@
+<?php
+
+if (!defined('sugarEntry') || !sugarEntry) {
+    die('Not A Valid Entry Point');
+}
+
+require_once 'modules/Configurator/controller.php';
+
+class CustomConfiguratorController extends ConfiguratorController
+{
+    public function process()
+    {
+        // Срабатывает при любой отправке формы Configurator, если передано поле system_name
+        if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_POST['system_name'])) {
+            /** @var Administration $admin */
+            $admin = BeanFactory::newBean('Administration');
+            $admin->saveSetting('system', 'name', trim($_POST['system_name']));
+        }
+
+        parent::process();
+    }
+}
