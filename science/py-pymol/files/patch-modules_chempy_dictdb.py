Description: Fix the chempy.dictdb server and client on Python 3.
  DictDBServer() called sys.setcheckinterval(0), which was removed in
  Python 3.9 (and has had no effect since 3.2), so drop the call.
  DictDBClient opened its socket streams in text mode, but pickle needs
  bytes, so the first request failed with "TypeError: write() argument
  must be str, not bytes"; open them as 'wb'/'rb'.
Issue ID: none
Changeset: none
TODO: Submit upstream; drop once a release includes the fix.

--- modules/chempy/dictdb.py.orig	2025-01-25 04:19:47 UTC
+++ modules/chempy/dictdb.py
@@ -496,8 +496,8 @@ class DictDBClient:
         if self.sock is None:
             self.sock=socket.socket(socket.AF_INET,socket.SOCK_STREAM)
             self.sock.connect((self.host,self.port))
-            self.send = self.sock.makefile('w')
-            self.recv = self.sock.makefile('r')
+            self.send = self.sock.makefile('wb')
+            self.recv = self.sock.makefile('rb')
         cPickle.dump(meth,self.send,1) # binary by default
         cPickle.dump(args,self.send,1)
         cPickle.dump(kwds,self.send,1)
@@ -562,8 +562,6 @@ class DictDBClient:
 class DictDBServer:
     def __init__(self,prefix,port=''):
 
-        sys.setcheckinterval(0)
-
         server_address = ('', port)
 
         ddbs = _DictDBServer(server_address, DictDBRequestHandler)
