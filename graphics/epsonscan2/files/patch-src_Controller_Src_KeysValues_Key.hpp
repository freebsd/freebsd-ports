--- src/Controller/Src/KeysValues/Key.hpp.orig	2026-11-13 08:55:16 UTC
+++ src/Controller/Src/KeysValues/Key.hpp
@@ -2,7 +2,6 @@
 #include "EpsonScan2.h"
 #include "KeyDataProvider.hpp"
 #include <ESCommonTypedef.h>
-#define BOOST_NO_CXX11_RVALUE_REFERENCES 1
 #include <boost/any.hpp>
 #include <memory>
 
