Invoke the native app-server directly, without resolving the npm wrapper
at plugin load time or searching a workspace-controlled PATH.

--- dsh/node_modules/@deepseek-ai/dsh-subagent-codex/src/run.ts.orig	1971-12-10 00:00:00 UTC
+++ dsh/node_modules/@deepseek-ai/dsh-subagent-codex/src/run.ts
@@ -8,9 +8,7 @@ import { randomUUID } from 'node:crypto'
  */
 
 import { randomUUID } from 'node:crypto'
-import { readFileSync, writeFileSync } from 'node:fs'
-import { createRequire } from 'node:module'
-import { dirname, resolve } from 'node:path'
+import { writeFileSync } from 'node:fs'
 import { brandString } from '@deepseek-ai/dsh-brand'
 import type { ContentBlock } from '@deepseek-ai/dsh-llm'
 import type { SessionId } from '@deepseek-ai/dsh-session'
@@ -35,23 +33,6 @@ export const DEFAULT_DISPOSE_GRACE_MS = 3_000
 /** Default POSIX grace between subprocess termination tiers. */
 export const DEFAULT_DISPOSE_GRACE_MS = 3_000
 
-interface CodexPackageManifest {
-  readonly bin: {
-    readonly codex: string
-  }
-}
-
-const codexPackageJsonPath = createRequire(import.meta.url).resolve('@openai/codex/package.json')
-const codexPackageManifest = JSON.parse(
-  readFileSync(codexPackageJsonPath, 'utf8'),
-) as CodexPackageManifest
-
-/** Absolute package-local JavaScript wrapper selected by the package manifest. */
-const CODEX_PACKAGE_BIN = resolve(
-  dirname(codexPackageJsonPath),
-  codexPackageManifest.bin.codex,
-)
-
 /** Profile-selectable non-interactive Codex permission mode. */
 export type CodexPermissionMode =
   | 'never'
@@ -128,12 +109,9 @@ export function codexStartupFailure(cause: unknown): E
   }, cause)
 }
 
-/**
- * Fixed package-local app-server command, independent of the host `PATH`.
- * @returns Node, the official wrapper, and the fixed app-server arguments.
- */
+/** Fixed FreeBSD app-server command, independent of the host `PATH`. */
 export function codexAppServerArgv(): string[] {
-  return [process.execPath, CODEX_PACKAGE_BIN, 'app-server', '--stdio']
+  return ['%%LOCALBASE%%/bin/codex', 'app-server', '--stdio']
 }
 
 /** Fully resolved inputs for one Codex app-server run. */
