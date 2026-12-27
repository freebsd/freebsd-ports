--- core/backend/MediaObjects/Services/UploadedFileDenormalizer.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/MediaObjects/Services/UploadedFileDenormalizer.php
@@ -32,7 +32,7 @@ final class UploadedFileDenormalizer implements Denorm
 
 final class UploadedFileDenormalizer implements DenormalizerInterface
 {
-    public function denormalize($data, string $type, string $format = null, array $context = []): File
+    public function denormalize($data, string $type, ?string $format = null, array $context = []): File
     {
         return $data;
     }
