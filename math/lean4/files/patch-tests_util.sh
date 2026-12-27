-- Fix mktemp usage to be compatible with FreeBSD.
-- FreeBSD's mktemp does not support --tmpdir/--directory flags the same way
-- GNU coreutils does; on FreeBSD those flags create the directory in CWD and
-- return a relative path, which breaks tests that pushd into subdirectories.
--- tests/util.sh.orig	2026-12-14 17:50:07 UTC
+++ tests/util.sh
@@ -8,7 +8,7 @@ LEAN_LINTER_ARGS=(-Dlinter.all=false)
 LEAN_LINTER_ARGS=(-Dlinter.all=false)
 
 # Temporary directory to store unnamed output files
-TMP_DIR="$(mktemp --tmpdir --directory lean4-test-suite.XXXXXXXXXX)"
+TMP_DIR="$(mktemp -d "${TMPDIR:-/tmp}/lean4-test-suite.XXXXXXXXXX")"
 trap 'rm -rf "$TMP_DIR"' EXIT
 
 function fail {
