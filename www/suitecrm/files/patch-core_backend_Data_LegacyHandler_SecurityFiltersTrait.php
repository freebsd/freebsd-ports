--- core/backend/Data/LegacyHandler/SecurityFiltersTrait.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/Data/LegacyHandler/SecurityFiltersTrait.php
@@ -43,7 +43,7 @@ trait SecurityFiltersTrait
      * @param string|null $table
      * @return string
      */
-    public function addSecurityWhereClause(SugarBean $bean, string $where, string $table = null): string
+    public function addSecurityWhereClause(SugarBean $bean, string $where, ?string $table = null): string
     {
         global $current_user, $sugar_config;
 
