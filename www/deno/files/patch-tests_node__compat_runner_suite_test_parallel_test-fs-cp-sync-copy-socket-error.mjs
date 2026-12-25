--- tests/node_compat/runner/suite/test/parallel/test-fs-cp-sync-copy-socket-error.mjs	2026-12-10 04:40:45 UTC
+++ tests/node_compat/runner/suite/test/parallel/test-fs-cp-sync-copy-socket-error.mjs
@@ -2,7 +2,8 @@ import assert from 'node:assert';
 import * as common from '../common/index.mjs';
 import { nextdir } from '../common/fs.js';
 import assert from 'node:assert';
-import { cpSync, mkdirSync } from 'node:fs';
+import { cpSync, mkdirSync, mkdtempSync, rmSync } from 'node:fs';
+import { tmpdir as osTmpdir } from 'node:os';
 import { createServer } from 'node:net';
 import { join } from 'node:path';
 import tmpdir from '../common/tmpdir.js';
@@ -23,7 +24,10 @@ tmpdir.refresh();
   const src = nextdir();
   mkdirSync(src);
   const dest = nextdir();
-  const sock = join(src, `${process.pid}.sock`);
+  // The path of a socket is limited (104 bytes on FreeBSD and macOS), which
+  // the directories of the tests may exceed: keep it near the root
+  const sockDir = mkdtempSync(join(osTmpdir(), 'cp-sock-'));
+  const sock = join(sockDir, `${process.pid}.sock`);
   const server = createServer();
   server.listen(sock);
   assert.throws(
@@ -31,4 +35,5 @@ tmpdir.refresh();
     { code: 'ERR_FS_CP_SOCKET' }
   );
   server.close();
+  rmSync(sockDir, { recursive: true });
 }
