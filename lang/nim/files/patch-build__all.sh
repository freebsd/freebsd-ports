--- build_all.sh.orig	2026-12-18 14:36:12 UTC
+++ build_all.sh
@@ -11,7 +11,7 @@ nimBuildCsourcesIfNeeded "$@"
 . ci/funs.sh
 nimBuildCsourcesIfNeeded "$@"
 
-echo_run bin/nim c --noNimblePath --skipUserCfg --skipParentCfg --hints:off koch
-echo_run ./koch boot -d:release --skipUserCfg --skipParentCfg --hints:off
-echo_run ./koch tools --skipUserCfg --skipParentCfg --hints:off
+# echo_run bin/nim c --noNimblePath --skipUserCfg --skipParentCfg --hints:off koch
+# echo_run ./koch boot -d:release --skipUserCfg --skipParentCfg --hints:off
+# echo_run ./koch tools --skipUserCfg --skipParentCfg --hints:off
 
