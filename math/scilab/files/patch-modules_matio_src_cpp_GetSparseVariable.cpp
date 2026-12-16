--- modules/matio/src/cpp/GetSparseVariable.cpp.orig	2026-10-15 12:10:57 UTC
+++ modules/matio/src/cpp/GetSparseVariable.cpp
@@ -110,10 +110,10 @@ matvar_t* GetSparseMatVar(types::Sparse* pSparse, cons
     /* Create Matlab Sparse matrix data */
     sparseData->nzmax = nonZeros;
     sparseData->nir = nonZeros;
-    sparseData->ir = rowIndexes;
+    sparseData->ir = (decltype(sparseData->ir))rowIndexes;
     /* sparseData->njc   = scilabSparse.nel + 1; */
     sparseData->njc = pSparse->getRows() + 1;
-    sparseData->jc = colIndexes;
+    sparseData->jc = (decltype(sparseData->jc))colIndexes;
     sparseData->ndata = nonZeros;
     /* get position data*/
     int* iPositVal = new int[nonZeros];
