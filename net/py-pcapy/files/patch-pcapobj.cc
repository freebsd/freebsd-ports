Description: Fix build with Python 3.13: use PyObject_CallObject() instead of
  PyEval_CallObject(), which was removed.
Issue ID: none
Changeset: none
TODO: Upstream is dead (no commits since 2019-07; the pcapy-ng fork already
  has this fix); keep locally.

--- pcapobj.cc.orig	2016-12-13 14:19:24 UTC
+++ pcapobj.cc
@@ -334,7 +334,7 @@ PythonCallBack(u_char *user,
   arglist = Py_BuildValue("Os#", hdr, packetdata, *len);
 #endif
 
-  result = PyEval_CallObject(pctx->pyfunc,arglist);
+  result = PyObject_CallObject(pctx->pyfunc,arglist);
 
   Py_XDECREF(arglist);
   if (result)
