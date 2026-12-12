--- IGC/Scripts/igc_create_linker_script.sh.orig
+++ IGC/Scripts/igc_create_linker_script.sh
@@ -1,61 +1,57 @@
-#!/bin/bash
+#!/bin/sh
 
 #Uses objdump to obtain global functions from object files - 2nd script argument
 #Creates a linker script in script's directory, with 1st argument as a name, sets every symbol as local, as the ones obtained as global
 
-readonly SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
-readonly NEWLINE=$'\n'
+SCRIPT_DIR=$( CDPATH= cd -- "$( dirname -- "$0" )" >/dev/null 2>&1 && pwd )
 
-readonly LINKER_SCRIPT=$1
-readonly BIF_LIBRARY=$2
-readonly DX10_LIBRARY=$3
-readonly DXIL_LIBRARY=$4
-readonly VULKAN_FE_LIBRARY=$5
+LINKER_SCRIPT=$1
+BIF_LIBRARY=$2
+DX10_LIBRARY=$3
+DXIL_LIBRARY=$4
+VULKAN_FE_LIBRARY=$5
 
 shift
 
 formatAndWriteSymbols() {
-   if [[ -n "${1}" ]]; then
-        formattedSymbols=$(echo "${1}" | awk '{print $NF}')
-        formattedSymbols=$(echo -e "${formattedSymbols}" | sed ':a;N;$!ba;s/\n/\n\t\t/g')
-        formattedSymbols="${formattedSymbols//${NEWLINE}/;${NEWLINE}}"
-
-        echo -e "\t\t$formattedSymbols;" >> ${SCRIPT_DIR}/${LINKER_SCRIPT}
+   if [ -n "${1}" ]; then
+        printf "%s\n" "${1}" | awk '{printf "\t\t%s;\n", $NF}' >> "${SCRIPT_DIR}/${LINKER_SCRIPT}"
    fi
 }
 
 #-----------------------------------------------------------------------------------------
 
-echo -e "{\n\t global:" > ${SCRIPT_DIR}/${LINKER_SCRIPT}
+printf "{\n\t global:\n" > "${SCRIPT_DIR}/${LINKER_SCRIPT}"
 
-if [[ "$BIF_LIBRARY" != "null" ]]; then
-    symbolsBIF=$(objdump -t $BIF_LIBRARY | grep " O " | grep " g " | grep -v hidden)
+if [ "$BIF_LIBRARY" != "null" ]; then
+    symbolsBIF=$(objdump -t "$BIF_LIBRARY" | grep " O " | grep " g " | grep -v hidden)
     formatAndWriteSymbols "$symbolsBIF"
 fi
 
-if [[ "$VULKAN_FE_LIBRARY" != "null" ]]; then
-    symbolsVFE=$(objdump -t $VULKAN_FE_LIBRARY | grep " F " | grep " g " | grep -v hidden)
+if [ "$VULKAN_FE_LIBRARY" != "null" ]; then
+    symbolsVFE=$(objdump -t "$VULKAN_FE_LIBRARY" | grep " F " | grep " g " | grep -v hidden)
     formatAndWriteSymbols "$symbolsVFE"
 
-    symbolsVFE=$(objdump -t $VULKAN_FE_LIBRARY | grep " w " | grep -v hidden)
+    symbolsVFE=$(objdump -t "$VULKAN_FE_LIBRARY" | grep " w " | grep -v hidden)
     formatAndWriteSymbols "$symbolsVFE"
 
-    symbolsVFE=$(objdump -t $VULKAN_FE_LIBRARY | grep " W " | grep -v hidden)
+    symbolsVFE=$(objdump -t "$VULKAN_FE_LIBRARY" | grep " W " | grep -v hidden)
     formatAndWriteSymbols "$symbolsVFE"
 fi
 
 for obj_file in "$@"; do
-    if [[ $obj_file == *.o ]]; then
-        symbols=$(objdump -t $obj_file | grep " F " | grep " g " | grep -v hidden)
+    case "$obj_file" in
+    *.o)
+        symbols=$(objdump -t "$obj_file" | grep " F " | grep " g " | grep -v hidden)
         formatAndWriteSymbols "$symbols"
 
-        symbols=$(objdump -t $obj_file | grep " w " | grep -v hidden)
+        symbols=$(objdump -t "$obj_file" | grep " w " | grep -v hidden)
         formatAndWriteSymbols "$symbols"
 
-        symbols=$(objdump -t $obj_file | grep " W " | grep -v hidden)
+        symbols=$(objdump -t "$obj_file" | grep " W " | grep -v hidden)
         formatAndWriteSymbols "$symbols"
-    fi
+        ;;
+    esac
 done
 
-echo -e "\tlocal: *;" >> ${SCRIPT_DIR}/${LINKER_SCRIPT}
-echo -e "};" >> ${SCRIPT_DIR}/${LINKER_SCRIPT}
+printf "\tlocal: *;\n};\n" >> "${SCRIPT_DIR}/${LINKER_SCRIPT}"
