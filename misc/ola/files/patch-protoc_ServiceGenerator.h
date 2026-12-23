--- protoc/ServiceGenerator.h.orig	2026-12-23 06:51:48 UTC
+++ protoc/ServiceGenerator.h
@@ -44,6 +44,13 @@
 #include <map>
 #include <string>
 
+// Compatibility definition for protobuf macro removed in newer versions.
+#ifndef GOOGLE_DISALLOW_EVIL_CONSTRUCTORS
+#define GOOGLE_DISALLOW_EVIL_CONSTRUCTORS(TypeName) \
+    TypeName(const TypeName&) = delete; \
+    TypeName& operator=(const TypeName&) = delete
+#endif  // GOOGLE_DISALLOW_EVIL_CONSTRUCTORS
+
 namespace ola {
 
 using google::protobuf::ServiceDescriptor;
