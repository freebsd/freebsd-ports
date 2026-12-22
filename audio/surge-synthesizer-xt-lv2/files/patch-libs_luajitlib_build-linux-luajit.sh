-- Use Clang instead of the hardcoded gcc on FreeBSD, and disable
-- stack-protector to avoid LuaJIT build errors.

--- libs/luajitlib/build-linux-luajit.sh.orig	2024-12-16 10:36:00 UTC
+++ libs/luajitlib/build-linux-luajit.sh
@@ -21,7 +21,7 @@ mkdir "${OD}" || error=1
 mkdir "${HD}" || error=1

 cp -r LuaJIT "${SD}" || error=1
 cd "${SD}/LuaJIT/src" || error=1

-make amalg "BUILDMODE=static" CFLAGS+=" -fPIC -fvisibility=hidden" || error=1
+make amalg "BUILDMODE=static" CC=cc HOST_CC=cc CFLAGS+=" -fPIC -fvisibility=hidden -fno-stack-protector" || error=1

 cp lib*a "${OD}" || error=1
 echo "${OD}"
