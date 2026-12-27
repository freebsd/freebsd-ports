--- core/backend/Schedulers/LegacyHandler/CronHandler.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/Schedulers/LegacyHandler/CronHandler.php
@@ -86,7 +86,7 @@ class CronHandler extends LegacyHandler
         return $this->systemConfigHandler->getSystemConfig('cron')?->getItems()['allowed_cron_users'] ?? [];
     }
 
-    public function isAllowedCronUser(string $user = null): bool
+    public function isAllowedCronUser(?string $user = null): bool
     {
         if ($user === null){
             $user = $this->getRunningUser();
