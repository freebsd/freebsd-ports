--- tests/napi/callback_scope_test.js.orig	2026-12-22 11:51:15 UTC
+++ tests/napi/callback_scope_test.js
@@ -47,6 +47,7 @@ Deno.test({
     const { libPrefix, libSuffix } = {
       darwin: { libPrefix: "lib", libSuffix: "dylib" },
       linux: { libPrefix: "lib", libSuffix: "so" },
+      freebsd: { libPrefix: "lib", libSuffix: "so" },
       windows: { libPrefix: "", libSuffix: "dll" },
     }[Deno.build.os];
     const nativeLib = `${targetDir}/${libPrefix}test_napi.${libSuffix}`;
