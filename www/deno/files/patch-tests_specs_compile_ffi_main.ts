--- tests/specs/compile/ffi/main.ts.orig	2026-12-22 11:51:15 UTC
+++ tests/specs/compile/ffi/main.ts
@@ -1,6 +1,7 @@ const [libPrefix, libSuffix] = {
 const [libPrefix, libSuffix] = {
   darwin: ["lib", "dylib"],
   linux: ["lib", "so"],
+  freebsd: ["lib", "so"],
   windows: ["", "dll"],
 }[Deno.build.os];
 const libPath = `${import.meta.dirname}/${libPrefix}test_ffi.${libSuffix}`;
