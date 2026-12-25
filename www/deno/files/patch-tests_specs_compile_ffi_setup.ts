--- tests/specs/compile/ffi/setup.ts	2026-12-09 21:31:41 UTC
+++ tests/specs/compile/ffi/setup.ts
@@ -2,6 +2,7 @@ const [libPrefix, libSuffix] = {
 const [libPrefix, libSuffix] = {
   darwin: ["lib", "dylib"],
   linux: ["lib", "so"],
+  freebsd: ["lib", "so"],
   windows: ["", "dll"],
 }[Deno.build.os];
 const libFileName = `${libPrefix}test_ffi.${libSuffix}`;
