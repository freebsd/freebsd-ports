--- vite.config.ts.orig	2026-12-12 18:28:03 UTC
+++ vite.config.ts
@@ -1,93 +1,17 @@
-import { defineConfig, lazyPlugins } from "vite-plus";
+import { defineConfig } from "vite";
 import vuePlugin from "@vitejs/plugin-vue";
 import legacy from "@vitejs/plugin-legacy";
 import { browserslistToTargets } from "lightningcss";
 import browserslist from "browserslist";
 import { visualizer } from "rollup-plugin-visualizer";
 import path from "path";
+import { fileURLToPath } from "url";
 
+const __dirname = path.dirname(fileURLToPath(import.meta.url));
 const frontendPort = Number(process.env.VITE_PORT) || 7071;
 const backendUrl = `http://localhost:${Number(process.env.VITE_BACKEND_PORT) || 7070}`;
 
 export default defineConfig({
-  run: {
-    cache: {
-      scripts: true,
-    },
-    tasks: {
-      build: {
-        command: "vp build",
-        cache: {
-          // node_modules layout differs between jobs that ran vitest and those that did not
-          input: [{ auto: true }, "!**/node_modules/**"],
-        },
-      },
-      openapi: {
-        command: "tsx scripts/state-schema/index.ts",
-        cache: {
-          // generated schema is an output, not an input
-          input: [{ auto: true }, "!server/openapi.state.yaml"],
-        },
-      },
-      test: {
-        command: "cross-env TZ=Europe/Berlin NODE_OPTIONS=--no-experimental-webstorage vp test",
-        cache: {
-          // vitest keeps its own result cache below node_modules
-          input: [{ auto: true }, "!**/node_modules/.vite/vitest/**"],
-        },
-      },
-    },
-  },
-  staged: {
-    "*": "vp check --fix",
-  },
-  lint: {
-    plugins: ["oxc", "typescript", "unicorn", "react"],
-    categories: {
-      correctness: "warn",
-    },
-    env: {
-      builtin: true,
-    },
-    overrides: [
-      {
-        files: ["assets/**/*.{ts,js,vue}", "tests/**/*.ts"],
-        rules: {
-          "no-param-reassign": "error",
-          "no-unused-vars": ["error", { ignoreRestSiblings: true }],
-          "vue/require-default-prop": "off",
-          "vue/no-reserved-component-names": "off",
-          "typescript/no-explicit-any": "off",
-        },
-        plugins: ["vue"],
-        env: {
-          es2026: true,
-          browser: true,
-          node: true,
-        },
-      },
-    ],
-    options: {},
-    jsPlugins: [
-      {
-        name: "vite-plus",
-        specifier: "vite-plus/oxlint-plugin",
-      },
-    ],
-    rules: {
-      "vite-plus/prefer-vite-plus-imports": "error",
-    },
-  },
-  fmt: {
-    printWidth: 100,
-    trailingComma: "es5",
-    sortPackageJson: false,
-    ignorePatterns: ["tests/custom-css.css"],
-    overrides: [
-      { files: ["**/*.vue"], options: { tabWidth: 4 } },
-      { files: ["i18n/glossary/*.json"], options: { tabWidth: 4 } },
-    ],
-  },
   root: "./assets",
   publicDir: "public",
   base: "./",
@@ -125,7 +49,7 @@ export default defineConfig({
       "/ws": { target: backendUrl.replace("http", "ws"), ws: true },
     },
   },
-  plugins: lazyPlugins(() => [
+  plugins: [
     legacy({
       modernPolyfills: ["es.promise.all-settled"],
     }),
@@ -137,5 +61,5 @@ export default defineConfig({
       },
     }),
     visualizer({ filename: "asset-stats.html" }),
-  ]),
+  ],
 });
