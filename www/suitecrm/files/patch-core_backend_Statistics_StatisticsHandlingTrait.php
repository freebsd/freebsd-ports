--- core/backend/Statistics/StatisticsHandlingTrait.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/Statistics/StatisticsHandlingTrait.php
@@ -144,7 +144,7 @@ trait StatisticsHandlingTrait
         string $key,
         string $dataType,
         SeriesResult $result,
-        ChartOptions $options = null
+        ?ChartOptions $options = null
     ): Statistic {
         $statistic = new Statistic();
         $statistic->setId($key);
