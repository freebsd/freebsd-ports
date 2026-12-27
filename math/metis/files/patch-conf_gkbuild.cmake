--- conf/gkbuild.cmake.orig	2022-12-05 13:27:57 UTC
+++ conf/gkbuild.cmake
@@ -31,8 +31,6 @@ if(VALGRIND)
   set(GK_COPTIONS "${GK_COPTIONS} -std=c99 -fno-strict-aliasing")
 if(VALGRIND)
   set(GK_COPTIONS "${GK_COPTIONS} -march=x86-64 -mtune=generic")
-else()
-  set(GK_COPTIONS "${GK_COPTIONS} -march=native")
 endif(VALGRIND)
   if(NOT MINGW)
       set(GK_COPTIONS "${GK_COPTIONS} -fPIC")
