--- dsh/node_modules/@deepseek-ai/dsh-util-ripgrep/src/index.ts.orig	1971-12-10 00:00:00 UTC
+++ dsh/node_modules/@deepseek-ai/dsh-util-ripgrep/src/index.ts
@@ -13,6 +13,7 @@ export function resolveRgPath(): Promise<string> {
  */
 export function resolveRgPath(): Promise<string> {
   rgPathPromise ??= Promise.resolve().then(async () => {
+    if (process.platform === 'freebsd') return '%%LOCALBASE%%/bin/rg'
     const executable = parse(process.execPath)
     const executableSidecar = process.platform === 'win32'
       ? join(executable.dir, `${executable.name}-rg.exe`)
