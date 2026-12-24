--- core/modules/Campaigns/Statistics/CampaignResponseByRecipientType.php.orig	2026-12-18 13:55:34 UTC
+++ core/modules/Campaigns/Statistics/CampaignResponseByRecipientType.php
@@ -188,7 +188,7 @@ class CampaignResponseByRecipientType extends LegacyHa
     }
 
 
-    public function generateQuery(array $query, string $id, array $activities, string $emailMarketingId = null): array
+    public function generateQuery(array $query, string $id, array $activities, ?string $emailMarketingId = null): array
     {
         global $db;
 
