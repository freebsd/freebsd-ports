--- tests/node_compat/runner/suite/test/parallel/test-fs-watch-ignore-recursive-glob-subdirectories.js	2026-12-10 15:07:44 UTC
+++ tests/node_compat/runner/suite/test/parallel/test-fs-watch-ignore-recursive-glob-subdirectories.js
@@ -47,7 +47,7 @@ function writeFiles() {
   fs.writeFileSync(testFilePath, 'console.log("hello-' + Date.now() + '")');
 }
 
-if (common.isMacOS) {
+if (common.isMacOS || common.isFreeBSD) {
   // Do the write with a delay to ensure that the OS is ready to notify us. See
   // https://github.com/nodejs/node/issues/52601.
   setTimeout(writeFiles, common.platformTimeout(100));
