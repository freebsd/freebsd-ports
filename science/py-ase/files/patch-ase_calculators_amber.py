-- Description: np.str was removed in NumPy 1.24; map() in the Amber calculator
--   built the atom names with it and raised AttributeError. Use str().
-- Changeset: none (upstream master has the same code)
-- Upstreamed: https://gitlab.com/ase/ase/-/work_items/2073:

--- ase/calculators/amber.py.orig	2026-04-08 17:15:18 UTC
+++ ase/calculators/amber.py
@@ -213,7 +213,7 @@ def map(atoms, top):
         for j in range(len(atoms)):
             if elements[j] == unique_elements[i]:
                 idx += 1
-                symbol = unique_elements[i] + np.str(idx)
+                symbol = unique_elements[i] + str(idx)
                 for k in range(len(atoms)):
                     if top.atoms[k].name == symbol:
                         p[0, k] = j
