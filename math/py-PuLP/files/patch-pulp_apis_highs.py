--- pulp/apis/highs.py.orig	2026-12-30 20:25:35 UTC
+++ pulp/apis/highs.py
@@ -121,7 +121,7 @@ class HiGHS_CMD(LpSolver_CMD):
         tmpMps, tmpSol, tmpOptions, tmpLog, tmpMst = self.create_tmp_files(
             lp.name, "mps", "sol", "HiGHS", "HiGHS_log", "mst"
         )
-        lp.writeMPS(tmpMps, with_objsense=True)
+        lp.writeMPS(tmpMps, with_objsense=True, mip=self.mip)
 
         file_options: list[str] = []
         file_options.append(f"solution_file={tmpSol}")
