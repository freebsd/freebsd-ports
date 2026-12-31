--- jd-gui-duo.sh.orig	2026-12-30 03:42:06 UTC
+++ jd-gui-duo.sh
@@ -1,10 +1,12 @@
-#!/bin/bash
-DIR="$(dirname "$0")"
-exec "$DIR/jre/bin/java" -ea \
+#!/bin/sh
+if [ -z "${JAVA_HOME}" ]; then
+  JAVA_HOME="%%JAVA_HOME%%"
+fi
+exec "${JAVA_HOME}/bin/java" -ea \
   -Djava.net.useSystemProxies=true \
   --add-opens java.base/java.net=ALL-UNNAMED \
   --add-opens java.desktop/javax.swing.plaf.basic=ALL-UNNAMED \
   --add-opens java.desktop/javax.swing.text=ALL-UNNAMED \
   --add-opens java.prefs/java.util.prefs=ALL-UNNAMED \
   --add-opens java.base/java.lang.ref=ALL-UNNAMED \
-  -cp "$DIR/lib/*" org.jd.gui.App "$@"
+  -cp "%%JAVAJARDIR%%/jd-gui-duo/*" org.jd.gui.App "$@"
