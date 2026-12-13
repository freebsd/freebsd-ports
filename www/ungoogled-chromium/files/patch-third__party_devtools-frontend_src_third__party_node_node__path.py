--- third_party/devtools-frontend/src/third_party/node/node_path.py.orig	2026-12-02 00:03:02 UTC
+++ third_party/devtools-frontend/src/third_party/node/node_path.py
@@ -29,6 +29,8 @@ def GetBinaryPath():
     relative = {
         'Darwin': (darwin_path, darwin_name, 'bin', 'node'),
         'Linux': ('linux', 'node-linux-x64', 'bin', 'node'),
+        'OpenBSD': ('openbsd', 'node-openbsd', 'bin', 'node'),
+        'FreeBSD': ('freebsd', 'node-freebsd', 'bin', 'node'),
         'Windows': ('win', 'node.exe'),
     }[platform.system()]
     devtools_checkout_path = os.path.join(os.path.dirname(__file__), *relative)
