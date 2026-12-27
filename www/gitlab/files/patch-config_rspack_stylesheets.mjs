--- config/rspack/stylesheets.mjs.orig	2026-12-20 17:48:40 UTC
+++ config/rspack/stylesheets.mjs
@@ -1,5 +1,5 @@ import path from 'node:path';
 import path from 'node:path';
-import { Logger } from 'sass';
+import * as sass from 'sass';
 import tailwindcss from 'tailwindcss/lib/plugin.js';
 import {
   resolveCompilationTargetsForVite,
@@ -68,10 +68,11 @@ function buildStylesheetRules({ sourceMap }) {
           loader: 'sass-loader',
           options: {
             api: 'modern-compiler',
+            implementation: sass,
             sourceMap,
             sassOptions: {
               loadPaths: resolveLoadPaths(),
-              logger: Logger.silent,
+              logger: sass.Logger.silent,
             },
           },
         },
