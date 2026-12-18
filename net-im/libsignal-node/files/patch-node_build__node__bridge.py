--- node/build_node_bridge.py.orig	2025-09-26 09:35:20 UTC
+++ node/build_node_bridge.py
@@ -139,7 +139,7 @@ def main(args: Optional[List[str]] = None) -> int:
         print(f"ERROR: Unknown value for --configuration '{configuration_name}'")
         return 1
 
-    node_os_name = options.os_name
+    node_os_name = "freebsd"
 
     node_arch = options.node_arch
     if node_arch is None:
@@ -160,6 +160,7 @@ def main(args: Optional[List[str]] = None) -> int:
             'darwin': 'apple-darwin',
             'win32': 'pc-windows-msvc',
             'linux': 'unknown-linux-gnu',
+            'freebsd': 'unknown-freebsd',
         }.get(node_os_name, node_os_name)
         cargo_target = f'{cargo_arch}-{cargo_target_suffix}'
 
@@ -179,7 +180,6 @@ def main(args: Optional[List[str]] = None) -> int:
         'cargo', 'build',
         '--target', cargo_target,
         '-p', 'libsignal-node',
-        '-p', 'libsignal-node-testing',
         '--features', ','.join(features)
     ]
     if configuration_name == 'Release':
@@ -302,19 +302,19 @@ def main(args: Optional[List[str]] = None) -> int:
         node_arch=node_arch,
         objcopy=objcopy,
     )
-    copy_to_prebuild_dir(
-        libs_in=libs_in,
-        lib_basename='signal_node_testing',
-        lib_format=lib_format,
-        debug_format=debug_format,
-        debug_format_for_checksum=debug_format_for_checksum,
-        prebuild_dir=os.path.join(os.path.dirname(prebuild_dir), 'testing', 'prebuilds'),
-        is_debug=(configuration_name == 'Debug'),
-        allow_debug_level_logs=allow_debug_level_logs,
-        node_os_name=node_os_name,
-        node_arch=node_arch,
-        objcopy=objcopy,
-    )
+#    copy_to_prebuild_dir(
+#        libs_in=libs_in,
+#        lib_basename='signal_node_testing',
+#        lib_format=lib_format,
+#        debug_format=debug_format,
+#        debug_format_for_checksum=debug_format_for_checksum,
+#        prebuild_dir=os.path.join(os.path.dirname(prebuild_dir), 'testing', 'prebuilds'),
+#        is_debug=(configuration_name == 'Debug'),
+#        allow_debug_level_logs=allow_debug_level_logs,
+#        node_os_name=node_os_name,
+#        node_arch=node_arch,
+#        objcopy=objcopy,
+#    )
 
     return 0
 
