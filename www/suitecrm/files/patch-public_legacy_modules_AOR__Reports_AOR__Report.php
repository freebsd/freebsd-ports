--- public/legacy/modules/AOR_Reports/AOR_Report.php.orig	2026-12-18 13:55:35 UTC
+++ public/legacy/modules/AOR_Reports/AOR_Report.php
@@ -1749,7 +1749,7 @@ class AOR_Report extends Basic
                                     $params[3] = 'day';
                                 }
                                 switch ($params[3]) {
-                                    case 'business_hours';
+                                    case 'business_hours':
                                         if ($params[0] === 'now') {
                                             $businessHours = BeanFactory::getBean('AOBH_BusinessHours');
                                             $amount = $params[2];
