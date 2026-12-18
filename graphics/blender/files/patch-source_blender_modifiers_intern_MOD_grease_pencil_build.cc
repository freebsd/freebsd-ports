-- build with oneTBB (upstream af82c3ca2d0f94978bc8b4178c623fbed9767068)

--- source/blender/modifiers/intern/MOD_grease_pencil_build.cc.orig
+++ source/blender/modifiers/intern/MOD_grease_pencil_build.cc
@@ -471,2 +471,3 @@
-  parallel_sort(
-      distances.begin(), distances.end(), [](Pair &a, Pair &b) { return a.value < b.value; });
+  parallel_sort(distances.begin(), distances.end(), [](const Pair &a, const Pair &b) {
+    return a.value < b.value;
+  });
