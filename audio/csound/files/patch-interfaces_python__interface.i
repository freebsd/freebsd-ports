Description: Fix build with Python 3.13: the SWIG interface used
  PyEval_ThreadsInitialized() and PyEval_CallObject(), both removed; treat
  threads as initialized on 3.9+ and use PyObject_CallObject().
Issue ID: none (the SWIG Python interface was removed upstream)
Changeset: https://github.com/csound/csound/releases/tag/7.0.0 (interface
  removed)
TODO: Not needed upstream (gone in Csound 7.0.0); drop when updating to 7.x.

--- interfaces/python_interface.i.orig	2020-08-13 23:03:03 UTC
+++ interfaces/python_interface.i
@@ -50,6 +50,14 @@
 
 %feature("autodoc", "1");
 %{
+    /* Python 3.13 removed PyEval_ThreadsInitialized(); threads are
+       always initialized since Python 3.9. */
+    #if PY_VERSION_HEX >= 0x03090000
+    #undef PyEval_ThreadsInitialized
+    #define PyEval_ThreadsInitialized() 1
+    #undef PyEval_InitThreads
+    #define PyEval_InitThreads() ((void)0)
+    #endif
     #include <cmath>
     #include <cstddef>
     #include "csound.h"
@@ -133,7 +141,7 @@ static void PythonMessageCallback(CSOUND
     // printf("MESS BEFORE \n");
     gst = PyGILState_Ensure();
     arg = Py_BuildValue("(s)", mbuf);
-    res =  PyEval_CallObject(pyfunc, arg);
+    res =  PyObject_CallObject(pyfunc, arg);
     if (res == NULL){
        PyErr_SetString(PyExc_TypeError, "Exception in callback");
     }else Py_DECREF(res);
@@ -160,7 +168,7 @@ static void VoidMessageCallback(CSOUND *
     MYFLT *val = (MYFLT *) v;
     gst = PyGILState_Ensure();
     arg = Py_BuildValue("(s)", chan);
-    res =  PyEval_CallObject(pyfunc, arg);
+    res =  PyObject_CallObject(pyfunc, arg);
     if (res == NULL){
        PyErr_SetString(PyExc_TypeError, "Exception in callback");
     }else{
@@ -184,7 +192,7 @@ static void VoidMessageCallback(CSOUND *
     MYFLT *val = (MYFLT *) v;
     gst = PyGILState_Ensure();
     arg = Py_BuildValue("(s,d)", chan, (double) *val);
-    res =  PyEval_CallObject(pyfunc, arg);
+    res =  PyObject_CallObject(pyfunc, arg);
     if (res == NULL){
        PyErr_SetString(PyExc_TypeError, "Exception in callback");
     }else Py_DECREF(res);
@@ -201,7 +209,7 @@ static int PythonMidiInOpen(CSOUND *in,
     PyGILState_STATE gst;
     gst = PyGILState_Ensure();
     arg = Py_BuildValue("(s)", name);
-    res =  PyEval_CallObject(pyfunc, arg);
+    res =  PyObject_CallObject(pyfunc, arg);
     if (res == NULL){
        PyErr_SetString(PyExc_TypeError, "Exception in callback");
     }else {
@@ -219,7 +227,7 @@ static int PythonMidiInClose(CSOUND *in,
     PyGILState_STATE gst;
     gst = PyGILState_Ensure();
     arg = Py_BuildValue("(O)", (PyObject *) udata);
-    res =  PyEval_CallObject(pyfunc, arg);
+    res =  PyObject_CallObject(pyfunc, arg);
     if (res == NULL){
        PyErr_SetString(PyExc_TypeError, "Exception in callback");
     }else  Py_DECREF(res);
@@ -238,7 +246,7 @@ static int PythonMidiRead(CSOUND *in, vo
     PyGILState_STATE gst;
     gst = PyGILState_Ensure();
     arg = Py_BuildValue("(O,i)", (PyObject *) udata, nBytes);
-    res =  PyEval_CallObject(pyfunc, arg);
+    res =  PyObject_CallObject(pyfunc, arg);
     if (res == NULL){
        PyErr_SetString(PyExc_TypeError, "Exception in callback");
     }else {
@@ -412,7 +420,7 @@ static void PythonCallback(void *p){
     PyGILState_STATE stat;
     CsoundPerformanceThread *t = (CsoundPerformanceThread *) p;
     stat = PyGILState_Ensure();
-    res = PyEval_CallObject(t->pydata.func, t->pydata.data);
+    res = PyObject_CallObject(t->pydata.func, t->pydata.data);
     if (res == NULL){
     PyErr_SetString(PyExc_TypeError, "Exception in callback");
      }
