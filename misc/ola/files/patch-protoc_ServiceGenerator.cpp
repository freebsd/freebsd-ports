--- protoc/ServiceGenerator.cpp.orig	2023-02-26 01:30:48 UTC
+++ protoc/ServiceGenerator.cpp
@@ -130,7 +130,8 @@ void ServiceGenerator::GenerateInterface(Printer* prin
   printer->Print(vars_,
     "\n"
     " private:\n"
-    "  GOOGLE_DISALLOW_EVIL_CONSTRUCTORS($classname$);\n"
+    "  $classname$(const $classname$&) = delete;\n"
+    "  $classname$& operator=(const $classname$&) = delete;\n"
     "};\n"
     "\n");
 }
@@ -178,7 +179,8 @@ void ServiceGenerator::GenerateStubDefinition(Printer*
     " private:\n"
     "  ola::rpc::RpcChannel* channel_;\n"
     "  bool owns_channel_;\n"
-    "  GOOGLE_DISALLOW_EVIL_CONSTRUCTORS($classname$_Stub);\n"
+    "  $classname$_Stub(const $classname$_Stub&) = delete;\n"
+    "  $classname$_Stub& operator=(const $classname$_Stub&) = delete;\n"
     "};\n"
     "\n");
 }
@@ -291,7 +293,7 @@ void ServiceGenerator::GenerateCallMethod(Printer* pri
     "    const ::google::protobuf::Message* request,\n"
     "    ::google::protobuf::Message* response,\n"
     "    ola::rpc::RpcService::CompletionCallback* done) {\n"
-    "  GOOGLE_DCHECK_EQ(method->service(), $classname$_descriptor_);\n"
+    "  assert(method->service() == $classname$_descriptor_);\n"
     "  switch (method->index()) {\n");
 
   for (int i = 0; i < descriptor_->method_count(); i++) {
@@ -308,9 +310,9 @@ void ServiceGenerator::GenerateCallMethod(Printer* pri
       "    case $index$:\n"
       "      $name$(\n"
       "          controller,\n"
-      "          ::google::protobuf::down_cast<\n"
+      "          static_cast<\n"
       "              const $input_type$*>(request),\n"
-      "          ::google::protobuf::down_cast<\n"
+      "          static_cast<\n"
       "              $output_type$*>(response),\n"
       "          done);\n"
       "      break;\n");
@@ -318,8 +320,8 @@ void ServiceGenerator::GenerateCallMethod(Printer* pri
 
   printer->Print(vars_,
     "    default:\n"
-    "      GOOGLE_LOG(FATAL) << \"Bad method index; this should never "
-    "happen.\";\n"
+    "      assert(false && \"Bad method index; this should never "
+    "happen.\");\n"
     "      break;\n"
     "  }\n"
     "}\n"
@@ -339,7 +341,7 @@ void ServiceGenerator::GenerateGetPrototype(RequestOrR
 
   printer->Print(vars_,
     "    const ::google::protobuf::MethodDescriptor* method) const {\n"
-    "  GOOGLE_DCHECK_EQ(method->service(), descriptor());\n"
+    "  assert(method->service() == descriptor());\n"
     "  switch (method->index()) {\n");
 
   for (int i = 0; i < descriptor_->method_count(); i++) {
@@ -358,8 +360,7 @@ void ServiceGenerator::GenerateGetPrototype(RequestOrR
 
   printer->Print(vars_,
     "    default:\n"
-    "      GOOGLE_LOG(FATAL) << \"Bad method index; this should never happen."
-    "\";\n"
+    "      assert(false && \"Bad method index; this should never happen.\");\n"
     "      return *static_cast< ::google::protobuf::Message*>(NULL);\n"
     "  }\n"
     "}\n"
