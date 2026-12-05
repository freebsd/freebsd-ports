--- src/CommonUtility/ESCommonTypedef.h.orig	2026-12-03 07:00:00 UTC
+++ src/CommonUtility/ESCommonTypedef.h
@@ -14,7 +14,6 @@
 
 #include <string>
 #include <sstream>
-#define BOOST_NO_CXX11_RVALUE_REFERENCES 1
 #include <boost/any.hpp>
 //#include <boost/unordered_map.hpp
 #include <unordered_map>
@@ -29,7 +28,11 @@
 typedef std::basic_string< ES_CHAR >				ESString;
 typedef std::basic_string< ES_CHAR_A >			ESStringA;
 typedef std::basic_string< ES_CHAR_W >			ESStringW;
+#if defined(__FreeBSD__)
+typedef std::basic_string< char16_t  > 		ESStringUTF16;
+#else
 typedef std::basic_string< uint16_t   > 		ESStringUTF16;
+#endif
 
 typedef std::deque< ESString  >					ESStringArray;
 typedef std::deque< ESStringA >					ESStringArrayA;
