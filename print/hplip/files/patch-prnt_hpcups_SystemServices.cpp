--- prnt/hpcups/SystemServices.cpp.orig	2026-11-12 09:33:02 UTC
+++ prnt/hpcups/SystemServices.cpp
@@ -43,7 +43,7 @@ SystemServices::SystemServices(int iLogLevel, int job_
         createTempFile(fname, &m_fp);
         if (m_fp)
         {
-            fchmod(fileno(m_fp), S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH);
+            fchmod(fileno(m_fp), S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
         }
     }
 }
