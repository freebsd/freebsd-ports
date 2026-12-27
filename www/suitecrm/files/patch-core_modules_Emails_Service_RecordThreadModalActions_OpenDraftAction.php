--- core/modules/Emails/Service/RecordThreadModalActions/OpenDraftAction.php.orig	2026-12-18 13:55:34 UTC
+++ core/modules/Emails/Service/RecordThreadModalActions/OpenDraftAction.php
@@ -212,7 +212,7 @@ class OpenDraftAction implements ProcessHandlerInterfa
     /**
      * @throws \Exception
      */
-    protected function getMapFields(Record $record = null): array
+    protected function getMapFields(?Record $record = null): array
     {
         $attributes = $record?->getAttributes() ?? [];
         $name = $this->getName($attributes);
