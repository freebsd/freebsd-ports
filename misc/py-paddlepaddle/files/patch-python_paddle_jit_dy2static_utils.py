Description: make_hashable() hashed numpy arrays with ndarray.tostring(),
  which was removed in NumPy 2.3, so paddle.jit.to_static raised
  AttributeError whenever a converted function received an ndarray
  argument.  Use ndarray.tobytes(), which returns the same bytes and
  exists in every supported NumPy.
Issue ID: none
Changeset: none (still x.tostring() on PaddlePaddle develop, 2026-10-14)
TODO: Report upstream; drop once upstream switches to tobytes().

--- python/paddle/jit/dy2static/utils.py.orig	2026-09-09 02:40:49 UTC
+++ python/paddle/jit/dy2static/utils.py
@@ -391,9 +391,9 @@ def make_hashable(x, error_msg=None):
         hash(x)
     except TypeError:
         if isinstance(x, np.ndarray):
-            # Note: `tostring()` will return the binary data from np.ndarray that
+            # Note: `tobytes()` will return the binary data from np.ndarray that
             # means different value will lead to different hash code.
-            return hash(x.tostring())
+            return hash(x.tobytes())
         elif isinstance(x, dict):
             # dict is order-insensitive
             return tuple(
