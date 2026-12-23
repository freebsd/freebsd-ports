Teach OpenCode's CLI build script about FreeBSD.

Upstream's target list only covers linux, darwin and win32, and its per-target
plugins assume native @parcel/watcher, Iroh and bytecode support, none of which
exists on FreeBSD:

  * add the freebsd arm64/x64 targets so `OPENCODE_TARGET=freebsd-<arch>`
    resolves and `Bun.build({ compile: { target: "bun-freebsd-<arch>" } })`
    produces a FreeBSD executable;
  * keep the real watcher binding on FreeBSD, since the port builds the native
    kqueue addon and installs it next to the executable;
  * leave the Iroh binding unavailable on FreeBSD, where upstream ships no
    native package (the server treats it as unavailable, like Intel Macs);
  * disable bytecode on FreeBSD, where bun does not emit it.

--- packages/cli/script/build.ts.orig	2026-12-20 06:36:25 UTC
+++ packages/cli/script/build.ts
@@ -58,6 +58,8 @@ const allTargets: {
   { os: "win32", arch: "arm64" },
   { os: "win32", arch: "x64" },
   { os: "win32", arch: "x64", avx2: false },
+  { os: "freebsd", arch: "arm64" },
+  { os: "freebsd", arch: "x64" },
 ]
 
 const targets =
@@ -176,6 +178,7 @@ export default { path: file, sha256: ${JSON.stringify(
   const parcelWatcherPlugin: BunPlugin = {
     name: "parcel-watcher-binding",
     setup(build) {
+      if (item.os === "freebsd") return
       build.onLoad({ filter: /filesystem[/\\]watcher-binding\.ts$/ }, () => ({
         contents: `export default () => require(${JSON.stringify(parcelWatcherPackage)})`,
         loader: "js",
@@ -185,7 +188,7 @@ export default { path: file, sha256: ${JSON.stringify(
   // The machine link's Iroh binding: this target's native package is embedded, and a target with none (Intel Macs)
   // gets `undefined`, which the server takes as Iroh being unavailable.
   const irohPackage =
-    item.os === "darwin" && item.arch === "x64"
+    item.os === "freebsd" || (item.os === "darwin" && item.arch === "x64")
       ? undefined
       : `@number0/iroh-${item.os}-${item.arch}${item.os === "linux" ? `-${item.abi === "musl" ? "musl" : "gnu"}` : item.os === "win32" ? "-msvc" : ""}`
   const irohBindingPlugin: BunPlugin = {
@@ -219,7 +222,7 @@ export default { path: file, sha256: ${JSON.stringify(
     external: ["node-gyp"],
     format: "esm",
     minify: true,
-    bytecode: true,
+    bytecode: item.os !== "freebsd",
     sourcemap: Script.channel === "dev" || Script.channel === "local" ? "inline" : "none",
     splitting: true,
     compile: {
