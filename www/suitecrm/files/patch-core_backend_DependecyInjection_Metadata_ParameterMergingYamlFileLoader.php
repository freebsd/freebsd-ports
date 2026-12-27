--- core/backend/DependecyInjection/Metadata/ParameterMergingYamlFileLoader.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/DependecyInjection/Metadata/ParameterMergingYamlFileLoader.php
@@ -37,7 +37,7 @@ abstract class ParameterMergingYamlFileLoader extends 
 
     abstract public function getBaseStructure(): array;
 
-    public function load(mixed $resource, string $type = null): mixed
+    public function load(mixed $resource, ?string $type = null): mixed
     {
         $key = $this->getParameterKey();
 
