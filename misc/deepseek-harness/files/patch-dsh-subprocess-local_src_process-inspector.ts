--- dsh/node_modules/@deepseek-ai/dsh-subprocess-local/src/process-inspector.ts.orig	1971-12-10 00:00:00 UTC
+++ dsh/node_modules/@deepseek-ai/dsh-subprocess-local/src/process-inspector.ts
@@ -540,6 +540,55 @@ class MacProcessInspector extends PosixProcessInspecto
   }
 
 }
+
+class FreeBSDProcessInspector extends PosixProcessInspector {
+  foregroundPgid(shellPid: number): number | undefined {
+    try {
+      const value = Number(this.internals.exec('/bin/ps', ['-ww', '-o', 'tpgid=', '-p', String(shellPid)]).trim())
+      return Number.isSafeInteger(value) && value > 0 ? value : undefined
+    } catch (_missingProcess) {
+      return undefined
+    }
+  }
+
+  isStdinWaiting(_pgid: number, _shellPid: number): boolean {
+    return false
+  }
+
+  // FreeBSD ps treats everything after '=' as a header, including commas.
+  private inspect(selection: string[]): ProcessSnapshot {
+    const output = this.internals.exec('/bin/ps', [
+      '-ww', ...selection, '-o', 'pid=', '-o', 'ppid=', '-o', 'sid=', '-o', 'state=', '-o', 'lstart=',
+    ])
+    const rows: ProcessRow[] = []
+    let complete = true
+    for (const line of output.split('\n')) {
+      if (!line.trim()) continue
+      const match = /^\s*(\d+)\s+(\d+)\s+(\d+)\s+(\S)\S*\s+(.+?)\s*$/.exec(line)
+      if (!match?.[5]) {
+        complete = false
+        continue
+      }
+      rows.push({
+        pid: Number(match[1]), parentPid: Number(match[2]), session: Number(match[3]),
+        state: match[4], started: match[5],
+      })
+    }
+    return new PosixProcessSnapshot(rows, complete)
+  }
+
+  isAlive(identity: ProcessIdentity): boolean {
+    try {
+      return this.inspect(['-p', String(identity.pid)]).alive(identity)
+    } catch (_missingProcess) {
+      return false
+    }
+  }
+
+  snapshot(): ProcessSnapshot {
+    return this.inspect(['-ax'])
+  }
+}
 
 /**
  * Create the supported platform inspector or fail at plugin load.
@@ -555,6 +604,7 @@ export function createProcessInspector(
 ): ProcessInspector {
   if (platform === 'linux') return new LinuxProcessInspector(arch, internals)
   if (platform === 'darwin') return new MacProcessInspector(internals)
+  if (platform === 'freebsd') return new FreeBSDProcessInspector(internals)
   if (platform === 'win32') return createWindowsProcessInspector()
   throw new Error(`subprocess-local: terminal inspection is unsupported on platform ${platform}`)
 }
