--- core/modules/Campaigns/Statistics/CampaignSendStatus.php.orig	2026-12-18 13:55:34 UTC
+++ core/modules/Campaigns/Statistics/CampaignSendStatus.php
@@ -178,7 +178,7 @@ class CampaignSendStatus extends LegacyHandler impleme
     }
 
 
-    public function generateQuery(array $query, string $id, array $activities, string $emailMarketingId = null): array
+    public function generateQuery(array $query, string $id, array $activities, ?string $emailMarketingId = null): array
     {
         global $db;
 
