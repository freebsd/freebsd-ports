Description: Use shlex.quote instead of pipes.quote (pipes was removed in
  Python 3.13).
Issue ID: none
Changeset: none
TODO: Upstream is dead (no commits since 2013); keep locally.

--- openssh_wrapper.py.orig	2026-10-12 20:00:21 UTC
+++ openssh_wrapper.py
@@ -8,7 +8,7 @@ import os
 import sys
 import subprocess
 import signal
-import pipes
+import shlex
 import tempfile
 import shutil
 
@@ -60,8 +60,8 @@ def b_quote(cmd_chunks):
     """
     quoted = []
     for chunk in cmd_chunks:
-        # pipes.quote works with text representation only
-        quoted.append(b(pipes.quote(u(chunk))))
+        # shlex.quote works with text representation only
+        quoted.append(b(shlex.quote(u(chunk))))
     return b(' ').join(quoted)
 
 
@@ -311,7 +311,7 @@ class SSHConnection(object):
             >>> get_scp_targets(['foo.txt', ], '/etc/passwd')
             ['/etc/passwd']
         """
-        result = self.run(b('test -d %s' % pipes.quote(u(target))))
+        result = self.run(b('test -d %s' % shlex.quote(u(target))))
         is_directory = result.returncode == 0
         if is_directory:
             ret = []
