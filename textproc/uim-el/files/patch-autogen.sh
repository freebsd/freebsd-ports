--- autogen.sh.orig	2026-12-06 11:56:21 UTC
+++ autogen.sh
@@ -3,5 +3,3 @@ ${AUTORECONF:-autoreconf} --force --install "$@"
 set -e
 
 ${AUTORECONF:-autoreconf} --force --install "$@"
-cd subprojects/sigscheme
-./autogen.sh "$@"
