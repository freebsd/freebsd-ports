--- evil-winrm.rb.orig	2026-12-29 21:22:20 UTC
+++ evil-winrm.rb
@@ -20,6 +20,21 @@ require 'thread'
 require 'shellwords'
 require 'thread'
 
+module GSSAPI
+  module LibGSSAPI
+    module FreeBSDLoader
+      def load_mit
+        ffi_lib ['libgssapi_krb5.so.122', 'libgssapi_krb5.so.2'], FFI::Library::LIBC
+        attach_variable :__GSS_C_NT_HOSTBASED_SERVICE, :GSS_C_NT_HOSTBASED_SERVICE, :pointer
+        attach_variable :__GSS_C_NT_EXPORT_NAME, :GSS_C_NT_EXPORT_NAME, :pointer
+        const_set(:GSS_C_NT_HOSTBASED_SERVICE, __GSS_C_NT_HOSTBASED_SERVICE)
+        const_set(:GSS_C_NT_EXPORT_NAME, __GSS_C_NT_EXPORT_NAME)
+      end
+    end
+    singleton_class.prepend(FreeBSDLoader)
+  end
+end
+
 # Constants
 
 # Version
