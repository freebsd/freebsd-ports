--- scripts/build_gdl.sh.orig	2026-12-24 12:57:56 UTC
+++ scripts/build_gdl.sh
@@ -226,6 +226,9 @@ elif [ ${BUILD_OS} == "macOS" ]; then
     case $(printf '%s' "${GSL_CBLAS_PROVIDER}" | tr '[:lower:]' '[:upper:]') in
         AUTO|FLEXIBLAS) BREW_PACKAGES+=(flexiblas) ;;
     esac
+elif [ ${BUILD_OS} == "FreeBSD" ]; then
+    log "Dependencies are handled by the port."
+    exit 0
 else
     log "Fatal error! Unknown OS: ${BUILD_OS}. This script only supports one of: Windows, Linux, macOS."
     exit 1
