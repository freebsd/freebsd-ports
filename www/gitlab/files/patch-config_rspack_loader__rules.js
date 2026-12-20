--- config/rspack/loader_rules.js.orig	2026-12-20 17:48:40 UTC
+++ config/rspack/loader_rules.js
@@ -223,6 +223,7 @@ function buildLoaderRules({ vueLoaderOptions = {}, min
           loader: 'sass-loader',
           options: {
             api: 'modern-compiler',
+            implementation: require('sass'),
           },
         },
       ],
