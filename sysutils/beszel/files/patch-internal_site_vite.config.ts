--- internal/site/vite.config.ts.orig	1979-11-30 00:00:00 UTC
+++ internal/site/vite.config.ts
@@ -1,19 +1,44 @@
-import { defineConfig } from "vite"
+import { defineConfig, type Plugin } from "vite"
 import path from "path"
+import { createRequire } from "module"
 import tailwindcss from "@tailwindcss/vite"
-import react from "@vitejs/plugin-react-swc"
 import { lingui } from "@lingui/vite-plugin"
+// @ts-ignore -- @babel/core ships no type declarations and @types/babel__core is not a dependency
+import { transformAsync } from "@babel/core"
 
+// FreeBSD: @swc/core publishes no native binding, and its wasm fallback cannot
+// run SWC plugins. Expand the Lingui macros with the Babel plugin that
+// @lingui/cli already depends on; esbuild handles TypeScript and JSX.
+const require = createRequire(import.meta.url)
+const linguiMacro = createRequire(require.resolve("@lingui/cli/api")).resolve("@lingui/babel-plugin-lingui-macro")
+
+function linguiMacroBabel(): Plugin {
+	return {
+		name: "lingui-macro-babel",
+		enforce: "pre",
+		async transform(code, id) {
+			const file = id.split("?")[0]
+			if (!/\.[jt]sx?$/.test(file) || file.includes("/node_modules/") || !/@lingui\/(core|react)\/macro/.test(code)) {
+				return null
+			}
+			const result = await transformAsync(code, {
+				filename: file,
+				babelrc: false,
+				configFile: false,
+				sourceMaps: true,
+				parserOpts: { plugins: file.endsWith("x") ? ["typescript", "jsx"] : ["typescript"] },
+				plugins: [linguiMacro],
+			})
+			return result?.code ? { code: result.code, map: result.map } : null
+		},
+	}
+}
+
 export default defineConfig({
 	base: "./",
-	plugins: [
-		react({
-			plugins: [["@lingui/swc-plugin", {}]],
-		}),
-		lingui(),
-		tailwindcss(),
-	],
+	plugins: [linguiMacroBabel(), lingui(), tailwindcss()],
 	esbuild: {
+		jsx: "automatic",
 		legalComments: "external",
 	},
 	resolve: {
