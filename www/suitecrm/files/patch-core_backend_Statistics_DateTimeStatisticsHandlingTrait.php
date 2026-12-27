--- core/backend/Statistics/DateTimeStatisticsHandlingTrait.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/Statistics/DateTimeStatisticsHandlingTrait.php
@@ -43,7 +43,7 @@ trait DateTimeStatisticsHandlingTrait
      * @return Statistic
      * @throws Exception
      */
-    protected function getDateDiffStatistic(string $key, string $start, string $end = null): Statistic
+    protected function getDateDiffStatistic(string $key, string $start, ?string $end = null): Statistic
     {
         /* @noinspection PhpIncludeInspection */
         require_once 'include/portability/Services/DateTime/DateTimeService.php';
