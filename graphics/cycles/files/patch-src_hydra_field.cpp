--- src/hydra/field.cpp.orig	2026-03-30 21:43:11 UTC
+++ src/hydra/field.cpp
@@ -32,14 +32,18 @@
   HdCyclesVolumeLoader(const std::string &filePath, const std::string &gridName)
       : VDBImageLoader(gridName)
   {
-    /* Disable delay loading and file copying, this has poor performance on network drives. */
-    const bool delay_load = false;
+    /* Disable delay loading and file copying, this has poor performance on network drives.
+     * OpenVDB 14 has removed both. */
     try {
       openvdb::io::File file(filePath);
 #  ifdef OPENVDB_USE_DELAYED_LOADING
       file.setCopyMaxBytes(0);
 #  endif
-      if (file.open(delay_load)) {
+#  if OPENVDB_LIBRARY_MAJOR_VERSION_NUMBER >= 14
+      if (file.open()) {
+#  else
+      if (file.open(false)) {
+#  endif
         grid = file.readGrid(gridName);
       }
     }
