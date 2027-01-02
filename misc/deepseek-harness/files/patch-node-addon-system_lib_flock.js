The npm package ships flock.c but only the compiled JS loader, not flock.ts.

--- dsh/node_modules/@deepseek-ai/node-addon-system/lib/flock.js.orig	1971-12-10 00:00:00 UTC
+++ dsh/node_modules/@deepseek-ai/node-addon-system/lib/flock.js
@@ -7,6 +7,10 @@ function loadBinding() {
     if (binding)
         return binding;
     const { platform, arch } = process;
+    if (platform === 'freebsd') {
+        binding = createRequire(import.meta.url)('../bin/system.node');
+        return binding;
+    }
     if (platform !== 'linux' && platform !== 'darwin') {
         throw Object.assign(new Error(`flock is not supported on ${platform}-${arch}`), {
             code: 'ERR_FLOCK_UNSUPPORTED_PLATFORM',
