--- prnt/hpcups/HPCupsFilter.cpp.orig	2026-11-12 09:33:02 UTC
+++ prnt/hpcups/HPCupsFilter.cpp
@@ -807,7 +807,7 @@ int HPCupsFilter::processRasterData(cups_raster_t *cup
                 createTempFile(szFileName, &cfp);
                 if (cfp)
                 {
-                    fchmod (fileno(cfp), S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH);
+                    fchmod (fileno(cfp), S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
                 }
             }
 
@@ -818,7 +818,7 @@ int HPCupsFilter::processRasterData(cups_raster_t *cup
                 createTempFile(szFileName, &kfp);
                 if (kfp)
                 {
-                    fchmod (fileno(kfp), S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH);
+                    fchmod (fileno(kfp), S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
                 }
             }
 
