--- core/modules/Documents/Service/SaveHandlers/CreateDocumentRevisionSaveHandler.php.orig	2026-12-18 13:55:34 UTC
+++ core/modules/Documents/Service/SaveHandlers/CreateDocumentRevisionSaveHandler.php
@@ -153,7 +153,7 @@ class CreateDocumentRevisionSaveHandler implements Rec
         ?Record $savedRecord,
         ?Record $inputRecord,
         MediaObjectInterface $mediaObject,
-        Record $currentRevision = null
+        ?Record $currentRevision = null
     ): void
     {
         $revisionNumber = $this->getNextRevisionNumber($inputRecord, $currentRevision);
