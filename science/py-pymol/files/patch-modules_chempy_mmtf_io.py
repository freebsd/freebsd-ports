Description: ndarray.tostring() was removed in NumPy 2.3; use tobytes() in
  NumbersBuffer.encode() and StringsBuffer.encode(), which back the
  chempy.mmtf.io.encode()/encode_int() Python API. PyMOL's own
  "save file.mmtf" goes through the C core and is not affected.
Issue ID: none
Changeset: none
TODO: Submit upstream; drop once a release includes the fix.

--- modules/chempy/mmtf/io.py.orig	2025-01-25 04:19:47 UTC
+++ modules/chempy/mmtf/io.py
@@ -130,7 +130,7 @@ class NumbersBuffer:
         return numpy.frombuffer(in_bytes, self.enctype).astype(self.dectype)
 
     def encode(self, in_ints):
-        return asarray(in_ints, self.enctype).tostring()
+        return asarray(in_ints, self.enctype).tobytes()
 
 class StringsBuffer:
     def __init__(self, nbytes, encoding='ascii'):
@@ -144,7 +144,7 @@ class StringsBuffer:
     def encode(self, strings):
         bstrings = numpy.fromiter((s.encode(self.encoding) for s in strings),
                 self.enctype, len(strings))
-        return bstrings.tostring()
+        return bstrings.tobytes()
 
 ########## STRATEGIES #############
 
