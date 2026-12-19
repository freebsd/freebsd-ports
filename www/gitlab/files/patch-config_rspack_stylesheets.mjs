--- config/rspack/stylesheets.mjs.orig	2026-12-16 05:29:52 UTC
+++ config/rspack/stylesheets.mjs
@@ -8,6 +8,7 @@ import { LIGHTNINGCSS_OPTIONS, STYLESHEET_QUERY, STYLE
 import tailwindConfig from '../tailwind.config.js';
 import { IS_EE, IS_JH, ROOT_PATH } from '../webpack.constants.js';
 import { LIGHTNINGCSS_OPTIONS, STYLESHEET_QUERY, STYLESHEET_QUERY_RE } from './loader_rules.js';
+import * as sass from 'sass';
 
 const ENTRY_PREFIX = 'styles/';
 
@@ -67,6 +68,7 @@ function buildStylesheetRules({ sourceMap }) {
         {
           loader: 'sass-loader',
           options: {
+            implementation: sass,
             api: 'modern-compiler',
             sourceMap,
             sassOptions: {
