Disable Solid's template validation in the production web UI build.

babel-plugin-jsx-dom-expressions validates every generated template with
parse5 when config.validate is enabled.  On FreeBSD/aarch64 this
intermittently gets stuck in postprocess/isInvalidMarkup and the web UI build
spins indefinitely.  The validation only warns about malformed template HTML,
so disable it for the release build.

--- packages/ui/vite.config.ts.orig
+++ packages/ui/vite.config.ts
@@ -6,7 +6,7 @@
 
 export default defineConfig({
   plugins: [
-    solidPlugin(),
+    solidPlugin({ solid: { validate: false } }),
     providerIconsPlugin(),
     iconsSpritesheet([
       {
PATCH
echo OK
