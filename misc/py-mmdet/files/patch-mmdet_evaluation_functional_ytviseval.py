Description: np.float was removed in NumPy 1.24; use np.float64 in the
  YouTube-VIS evaluation (accumulate()).
Issue ID: none
Changeset: none (upstream main still uses np.float)
TODO: Submit upstream; drop once a release includes the fix.

--- mmdet/evaluation/functional/ytviseval.py.orig	2024-01-05 06:24:26 UTC
+++ mmdet/evaluation/functional/ytviseval.py
@@ -441,8 +441,8 @@ class YTVISeval:
                     fps = np.logical_and(
                         np.logical_not(dtm), np.logical_not(dtIg))
 
-                    tp_sum = np.cumsum(tps, axis=1).astype(dtype=np.float)
-                    fp_sum = np.cumsum(fps, axis=1).astype(dtype=np.float)
+                    tp_sum = np.cumsum(tps, axis=1).astype(dtype=np.float64)
+                    fp_sum = np.cumsum(fps, axis=1).astype(dtype=np.float64)
                     for t, (tp, fp) in enumerate(zip(tp_sum, fp_sum)):
                         tp = np.array(tp)
                         fp = np.array(fp)
