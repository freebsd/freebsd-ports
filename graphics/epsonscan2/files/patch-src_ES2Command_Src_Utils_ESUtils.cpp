--- src/ES2Command/Src/Utils/ESUtils.cpp.orig	2026-11-13 08:55:15 UTC
+++ src/ES2Command/Src/Utils/ESUtils.cpp
@@ -167,14 +167,14 @@ ESIndexSet AnyArrayToIndexSet( ESAnyArra
 // trim from start
 ESStringA& LTrimSpace(ESStringA& s)
 {
-	s.erase(s.begin(), std::find_if(s.begin(), s.end(), std::not1(std::ptr_fun<int, int>(std::isspace))));
+	s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](char c){ return !std::isspace(c); }));
 	return s;
 }
 
 // trim from end
 ESStringA& RTrimSpace(ESStringA& s)
 {
-	s.erase(std::find_if(s.rbegin(), s.rend(), std::not1(std::ptr_fun<int, int>(std::isspace))).base(), s.end());
+	s.erase(std::find_if(s.rbegin(), s.rend(), [](char c){ return !std::isspace(c); }).base(), s.end());
 	return s;
 }
 
@@ -269,4 +269,4 @@ ESErrorCode RegQueryDWORDValue(HKEY hKey
 	}
 	return err;
 }
-#endif
\ No newline at end of file
+#endif
