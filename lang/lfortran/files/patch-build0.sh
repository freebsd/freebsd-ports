--- build0.sh.orig	2026-12-15 21:54:07 UTC
+++ build0.sh
@@ -11,7 +11,7 @@ PYTHON=${PYTHON:-python}
 PYTHON=${PYTHON:-python}
 
 # Generate the `version` file (sourced: Windows cannot run the script directly)
-source ci/version.sh
+#source ci/version.sh
 
 # Generate a Fortran AST from AST.asdl (C++)
 "${PYTHON}" src/libasr/asdl_cpp.py grammar/AST.asdl src/lfortran/ast.h
