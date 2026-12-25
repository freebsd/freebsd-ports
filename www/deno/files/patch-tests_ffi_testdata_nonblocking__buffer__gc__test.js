--- tests/ffi/testdata/nonblocking_buffer_gc_test.js	2026-12-09 23:00:01 UTC
+++ tests/ffi/testdata/nonblocking_buffer_gc_test.js
@@ -9,6 +9,7 @@ const [libPrefix, libSuffix] = {
 const [libPrefix, libSuffix] = {
   darwin: ["lib", "dylib"],
   linux: ["lib", "so"],
+  freebsd: ["lib", "so"],
   windows: ["", "dll"],
 }[Deno.build.os];
 const libPath = `${targetDir}/${libPrefix}test_ffi.${libSuffix}`;
