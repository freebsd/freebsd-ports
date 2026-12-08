--- prnt/backend/hp.c.orig	2026-11-12 09:33:02 UTC
+++ prnt/backend/hp.c
@@ -655,7 +655,7 @@ static FILE* create_out_file(char* job_id, char* user_
 
     if (temp_fp)
     {
-        fchmod(fileno(temp_fp), S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH);
+        fchmod(fileno(temp_fp), S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
     }
     else
     {
