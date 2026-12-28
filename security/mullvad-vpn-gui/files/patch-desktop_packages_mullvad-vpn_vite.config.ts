--- desktop/packages/mullvad-vpn/vite.config.ts.orig	2026-11-13 00:00:00 UTC
+++ desktop/packages/mullvad-vpn/vite.config.ts
@@ -36,11 +36,14 @@
 const MAIN = process.env.NODE_ENV === 'test' ? 'test/e2e/setup/main.ts' : 'src/main/index.ts';
 const OUT_DIR = 'build';
 
+// FreeBSD uses the same desktop integration as Linux.
+const PLATFORM = process.platform === 'freebsd' ? 'linux' : process.platform;
+
 const viteConfig = defineConfig({
   define: {
     global: 'window',
     process: {
-      platform: process.platform,
+      platform: PLATFORM,
       env: {
         NODE_ENV: process.env.NODE_ENV,
       },
@@ -75,6 +78,7 @@
           // replace the references in the production build with the string value.
           define: {
             'process.env.NODE_ENV': `"${process.env.NODE_ENV}"`,
+            'process.platform': `"${PLATFORM}"`,
           },
           build: {
             outDir: OUT_DIR,
@@ -114,6 +118,9 @@
       preload: {
         input: 'src/renderer/preload.ts',
         vite: {
+          define: {
+            'process.platform': `"${PLATFORM}"`,
+          },
           build: {
             outDir: OUT_DIR,
             rollupOptions: {
