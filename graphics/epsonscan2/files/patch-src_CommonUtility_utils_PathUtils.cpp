--- src/CommonUtility/utils/PathUtils.cpp.orig	2026-11-13 08:55:15 UTC
+++ src/CommonUtility/utils/PathUtils.cpp
@@ -42,7 +42,8 @@ BOOL GetTempFileName(ESString DirName, ESString Prefix
 {
 
 	size_t path_len = DirName.length() + Prefix.length() + strlen("XXXXXX");
-	char *buf = (char *)malloc(path_len + 1);
+	// +2 for path separator added in ES_AddBackYen
+	char *buf = (char *)malloc(path_len + 2);
 
 	buf[path_len] = 0;
 	ES_CMN_FUNCS::PATH::ES_AddBackYen(DirName);
@@ -57,7 +58,7 @@ BOOL GetTempFileName(ESString DirName, ESString Prefix
 	}
  	FILE* fp = fdopen(fd, "w");
 
-	memcpy(TempFile, buf, path_len+1);
+	memcpy(TempFile, buf, path_len+2);
  	fclose(fp);
 	free(buf);
 
@@ -792,7 +793,6 @@ namespace ES_CMN_FUNCS
 						else
 						{
 							bResult = TRUE;
-							break;
 						}
 					}
 #endif
