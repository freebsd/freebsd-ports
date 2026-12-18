--- IGC/Scripts/igc_create_linker_script.sh.orig	2026-12-09 15:28:35 UTC
+++ IGC/Scripts/igc_create_linker_script.sh
@@ -1,4 +1,4 @@
-#!/bin/bash
+#!/bin/sh

 # Collect exported symbols from objects and libraries and write a linker
 # version script next to this script. IGC_SYMBOL_NM reads LLVM bitcode that
@@ -9,15 +9,15 @@
 # global data objects; every other library and each *.o argument contributes
 # functions.

-SCRIPT_DIR=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" \
+SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" \
     >/dev/null 2>&1 && pwd) || exit 1
 readonly SCRIPT_DIR

 required_args=3
 usage='<script> <bif> <vulkan> [objects...]'

-if [[ $# -lt $required_args ]]; then
-    printf 'Usage: %s %s\n' "${BASH_SOURCE[0]}" "$usage" >&2
+if [ $# -lt "$required_args" ]; then
+    printf 'Usage: %s %s\n' "$0" "$usage" >&2
     exit 2
 fi

@@ -35,11 +35,9 @@
 # Non-hidden global functions, then lower- and upper-case weak symbols. Each
 # filter is a separate pass over the table so the order is kept without
 # buffering; a line matching several filters is repeated.
-readonly -a OBJDUMP_FUNCTION_FILTERS=(
-    '/ F / && / g / && !/hidden/'
-    '/ w / && !/hidden/'
-    '/ W / && !/hidden/'
-)
+readonly OBJDUMP_FUNC_GLOBAL_FILTER='/ F / && / g / && !/hidden/'
+readonly OBJDUMP_FUNC_WEAK_LOWER_FILTER='/ w / && !/hidden/'
+readonly OBJDUMP_FUNC_WEAK_UPPER_FILTER='/ W / && !/hidden/'
 readonly OBJDUMP_PRINT_NAME='{ print $NF }'

 # Marker symbol of a GCC slim-LTO object. Its real symbols live in LTO
@@ -61,7 +59,7 @@
 script_file=

 remove_work_dir() {
-    if [[ -n "$work_dir" ]]; then
+    if [ -n "$work_dir" ]; then
         rm -rf -- "$work_dir"
     fi
 }
@@ -92,13 +90,18 @@
     local kind=$1
     local file=$2
     local filter
-    local -a filters=("${OBJDUMP_FUNCTION_FILTERS[@]}")

-    if [[ "$kind" == objects ]]; then
-        filters=("$OBJDUMP_OBJECTS_FILTER")
-    fi
     : > "$symbols_file" || fail "could not write '$symbols_file'"
-    for filter in "${filters[@]}"; do
+    if [ "$kind" = objects ]; then
+        awk "$OBJDUMP_OBJECTS_FILTER $OBJDUMP_PRINT_NAME" "$table_file" >> "$symbols_file" ||
+            fail "awk failed while filtering objdump output for '$file'"
+        return 0
+    fi
+    for filter in \
+        "$OBJDUMP_FUNC_GLOBAL_FILTER" \
+        "$OBJDUMP_FUNC_WEAK_LOWER_FILTER" \
+        "$OBJDUMP_FUNC_WEAK_UPPER_FILTER"
+    do
         awk "$filter $OBJDUMP_PRINT_NAME" "$table_file" >> "$symbols_file" ||
             fail "awk failed while filtering objdump output for '$file'"
     done
@@ -111,7 +114,7 @@
     local file=$2
     local types='^[TWV]$'

-    [[ "$kind" == objects ]] && types='^[DBR]$'
+    [ "$kind" = objects ] && types='^[DBR]$'

     if ! "$NM_TOOL" --defined-only "$file" \
             > "$table_file" 2> "$error_file"; then
@@ -139,7 +142,7 @@
         return 0
     fi

-    if [[ -z "$NM_TOOL" ]]; then
+    if [ -z "$NM_TOOL" ]; then
         fail "objdump cannot read '$file':" \
             "$(first_line_or_unknown "$error_file"); no llvm-nm is set." \
             'Set IGC_OPTION__SYMBOL_NM to an llvm-nm executable.'
@@ -149,7 +152,7 @@

 # Format this input's symbols and append them to the staged script.
 append_symbols() {
-    [[ -s "$symbols_file" ]] || return 0
+    [ -s "$symbols_file" ] || return 0
     awk '{ printf "\t\t%s;\n", $0 }' "$symbols_file" >> "$staged_file" ||
         fail "could not write '$staged_file'"
 }
@@ -170,24 +173,27 @@
 : > "$staged_file" ||
     fail "could not create '$staged_file'"

-if [[ "$BIF_LIBRARY" != null ]]; then
+if [ "$BIF_LIBRARY" != null ]; then
     export_symbols objects "$BIF_LIBRARY"
 fi


-if [[ "$VULKAN_FE_LIBRARY" != null ]]; then
+if [ "$VULKAN_FE_LIBRARY" != null ]; then
     export_symbols functions "$VULKAN_FE_LIBRARY"
 fi

 for object_file in "$@"; do
-    [[ "$object_file" == *.o ]] || continue
+    case "$object_file" in
+        *.o) ;;
+        *) continue ;;
+    esac
     export_symbols functions "$object_file"
 done

 # An empty "global:" section is a syntax error in a version script.
 printf '{\n' > "$script_file" ||
     fail "could not create '$script_file'"
-if [[ -s "$staged_file" ]]; then
+if [ -s "$staged_file" ]; then
     printf '\tglobal:\n' >> "$script_file" ||
         fail "could not write '$script_file'"
     cat -- "$staged_file" >> "$script_file" ||
@@ -195,6 +201,6 @@
 fi
 printf '\tlocal: *;\n};\n' >> "$script_file" ||
     fail "could not finish '$script_file'"
-[[ ! -d "$OUTPUT_FILE" ]] || fail "'$OUTPUT_FILE' is a directory"
+[ ! -d "$OUTPUT_FILE" ] || fail "'$OUTPUT_FILE' is a directory"
 mv -f -- "$script_file" "$OUTPUT_FILE" ||
     fail "could not write '$OUTPUT_FILE'"
