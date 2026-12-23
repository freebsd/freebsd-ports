--- protoc/CppFileGenerator.cpp.orig	2023-02-26 01:30:48 UTC
+++ protoc/CppFileGenerator.cpp
@@ -51,7 +51,6 @@ using google::protobuf::io::Printer;
 using google::protobuf::FileDescriptor;
 using google::protobuf::ServiceDescriptor;
 using google::protobuf::io::Printer;
-using std::auto_ptr;
 using std::string;
 
 
@@ -93,6 +92,7 @@ void FileGenerator::GenerateHeader(Printer *printer) {
     "// NOLINT(build/header_guard)\n"
     "#define PROTOBUF_$filename_identifier$__INCLUDED\n"
     "\n"
+    "#include <cassert>\n"
     "#include <google/protobuf/service.h>\n"
     "\n"
     "#include \"$basename$.pb.h\"\n"
@@ -129,8 +129,9 @@ void FileGenerator::GenerateImplementation(Printer *pr
     // TODO(Peter): This should be a full path to remove the lint error
     "#include \"$file$.pb.h\"\n"
     "\n"
+    "#include <cassert>\n"
     "#include <google/protobuf/descriptor.h>  // NOLINT(build/include)\n"
-    "#include <google/protobuf/stubs/once.h>\n"
+    "#include <absl/base/call_once.h>\n"
     "\n"
     "#include \"common/rpc/RpcChannel.h\"\n"
     "#include \"common/rpc/RpcController.h\"\n"
@@ -215,7 +216,7 @@ void FileGenerator::GenerateBuildDescriptors(Printer* 
       "    \"$filename$\");\n"
       // Note that this GOOGLE_CHECK is necessary to prevent a warning about
       // "file" being unused when compiling an empty .proto file.
-      "GOOGLE_CHECK(file != NULL);\n",
+      "assert(file != NULL);\n",
       "filename", m_file->name());
 
     for (int i = 0; i < m_file->service_count(); i++) {
@@ -253,8 +254,8 @@ void FileGenerator::GenerateBuildDescriptors(Printer* 
       "namespace {\n"
       "\n"
       "inline void protobuf_AssignDescriptorsOnce() {\n"
-      "  static ::google::protobuf::internal::once_flag once;\n"
-      "  ::google::protobuf::internal::call_once(once,\n"
+      "  static absl::once_flag once;\n"
+      "  absl::call_once(once,\n"
       "    &$assigndescriptorsname$);\n"
       "}\n"
       "\n",
