--- core/backend/Schedulers/Service/Scheduler/Jobs/PruneDatabaseScheduler.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/Schedulers/Service/Scheduler/Jobs/PruneDatabaseScheduler.php
@@ -99,7 +99,7 @@ class PruneDatabaseScheduler extends LegacyHandler imp
         );
     }
 
-    protected function callLegacyPruneDatabase(callable $onRecordDelete = null): bool
+    protected function callLegacyPruneDatabase(?callable $onRecordDelete = null): bool
     {
         $this->init();
 
