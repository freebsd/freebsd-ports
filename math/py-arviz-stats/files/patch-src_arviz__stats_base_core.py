--- src/arviz_stats/base/core.py.orig	2026-12-21 08:37:24 UTC
+++ src/arviz_stats/base/core.py
@@ -169,10 +169,13 @@ class _CoreBase:
         ary = np.asarray(ary)
         if ary.dtype.kind == "b":
             ary = ary.astype(float)
+        _kwargs = {"axis": axis, "method": method}
+        if weights is not None:
+            _kwargs["weights"] = weights
         if skipna:
-            result = np.nanquantile(ary, quantile, axis=axis, method=method, weights=weights)
+            result = np.nanquantile(ary, quantile, **_kwargs)
         else:
-            result = np.quantile(ary, quantile, axis=axis, method=method, weights=weights)
+            result = np.quantile(ary, quantile, **_kwargs)
         if np.ndim(quantile) == 0:
             return result
         return np.moveaxis(result, 0, -1)
