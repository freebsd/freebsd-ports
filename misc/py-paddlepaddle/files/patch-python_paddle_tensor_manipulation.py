Description: unbind() converted a NumPy scalar axis with np.asscalar(),
  which was removed in NumPy 1.23.  Use the equivalent axis.item().
  Note that the preceding isinstance(axis, int) check already rejects
  NumPy integer scalars on Python 3, so the branch is effectively dead
  code; the change only removes the reference to the removed API.
Issue ID: none
Changeset: none (still np.asscalar(axis) on PaddlePaddle develop, 2026-10-14)
TODO: Report upstream; drop once upstream removes np.asscalar().

--- python/paddle/tensor/manipulation.py.orig	2026-09-09 02:40:49 UTC
+++ python/paddle/tensor/manipulation.py
@@ -4412,7 +4412,7 @@ def unbind(input: Tensor, axis: int = 0)
         return _C_ops.unbind(input, axis)
     else:
         if isinstance(axis, np.generic):
-            axis = np.asscalar(axis)
+            axis = axis.item()
         input_shape = input.shape
         axis_ = axis if axis >= 0 else len(input_shape) + axis
         num = input_shape[axis_]
