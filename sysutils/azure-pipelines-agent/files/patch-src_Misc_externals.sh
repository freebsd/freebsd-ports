--- src/Misc/externals.sh.orig	2026-11-30 16:21:49 UTC
+++ src/Misc/externals.sh
@@ -4,7 +4,7 @@ L1_MODE=$4
 LAYOUT_DIR=$3
 L1_MODE=$4
 
-INCLUDE_NODE20=${INCLUDE_NODE20:-true}
+INCLUDE_NODE20=${INCLUDE_NODE20:-false}
 INCLUDE_NODE24=${INCLUDE_NODE24:-true}
 if [[ "${PACKAGE_TYPE:-agent}" == "pipelines-agent" ]]; then
     INCLUDE_NODE20=false
@@ -271,25 +271,6 @@ else
             acquireExternalTool "${CONTAINER_URL}/nodejs/${ARCH}/node-v${NODE20_VERSION}-${ARCH}.tar.gz" node20_1/bin fix_nested_dir false node_alpine_arm64
         fi
         acquireExternalTool "${CONTAINER_URL}/nodejs/${ARCH}/node-v${NODE24_VERSION}-${ARCH}.tar.gz" node24/bin fix_nested_dir false node_alpine_arm64
-    elif [[ "$PACKAGERUNTIME" == "freebsd-x64" ]]; then
-        LOCALBASE=$(sysctl -n user.localbase)
-
-        # Create a link to node only for FreeBSD.
-        if [[ "$INCLUDE_NODE6" == "true" ]]; then
-            linkExternalTool "${LOCALBASE}/bin/node" node/bin node
-        fi
-        if [[ "$INCLUDE_NODE10" == "true" ]]; then
-            linkExternalTool "${LOCALBASE}/bin/node" node10/bin node
-        fi
-        if [[ "$INCLUDE_NODE16" == "true" ]]; then
-            linkExternalTool "${LOCALBASE}/bin/node" node16/bin node
-        fi
-        if [[ "$INCLUDE_NODE20" == "true" ]]; then
-            linkExternalTool "${LOCALBASE}/bin/node" node20_1/bin node
-        fi
-        if [[ "$INCLUDE_NODE24" == "true" ]]; then
-            linkExternalTool "${LOCALBASE}/bin/node" node24/bin node
-        fi
     else
         case $PACKAGERUNTIME in
             "linux-musl-x64") ARCH="linux-x64-musl";;
@@ -297,31 +278,44 @@ else
             "linux-arm") ARCH="linux-armv7l";;
             "linux-arm64") ARCH="linux-arm64";;
             "osx-x64") ARCH="darwin-x64";;
+            freebsd*64)
+                LOCALBASE=$(sysctl -n user.localbase)
+
+                # Create a link to node only for FreeBSD.
+                if [[ "$INCLUDE_NODE6" == "true" ]]; then
+                    linkExternalTool "${LOCALBASE}/bin/node" node/bin node
+                fi
+                if [[ "$INCLUDE_NODE10" == "true" ]]; then
+                    linkExternalTool "${LOCALBASE}/bin/node" node10/bin node
+                fi
+                if [[ "$INCLUDE_NODE16" == "true" ]]; then
+                    linkExternalTool "${LOCALBASE}/bin/node" node16/bin node
+                fi
+                if [[ "$INCLUDE_NODE20" == "true" ]]; then
+                    linkExternalTool "${LOCALBASE}/bin/node" node20_1/bin node
+                fi
+                if [[ "$INCLUDE_NODE24" == "true" ]]; then
+                    linkExternalTool "${LOCALBASE}/bin/node" node24/bin node
+                fi
+                ;;
             *) echo "Unknown PACKAGERUNTIME: ${PACKAGERUNTIME}"; exit 1;;
         esac
-
-        if [[ "$INCLUDE_NODE20" == "true" ]]; then
-            acquireExternalTool "${NODE_URL}/v${NODE20_VERSION}/node-v${NODE20_VERSION}-${ARCH}.tar.gz" node20_1 fix_nested_dir
-        fi
-        if [[ "$INCLUDE_NODE24" == "true" ]]; then
-            acquireExternalTool "${NODE_URL}/v${NODE24_VERSION}/node-v${NODE24_VERSION}-${ARCH}.tar.gz" node24 fix_nested_dir
-        fi
     fi
     # remove `npm`, `npx`, `corepack`, and related `node_modules` from the `externals/node*` agent directory
     # they are installed along with node, but agent does not use them
 
     if [[ "$INCLUDE_NODE20" == "true" ]]; then
         rm -rf "$LAYOUT_DIR/externals/node20_1/lib"
-        rm "$LAYOUT_DIR/externals/node20_1/bin/npm"
-        rm "$LAYOUT_DIR/externals/node20_1/bin/npx"
-        rm "$LAYOUT_DIR/externals/node20_1/bin/corepack"
+        rm -f "$LAYOUT_DIR/externals/node20_1/bin/npm"
+        rm -f "$LAYOUT_DIR/externals/node20_1/bin/npx"
+        rm -f "$LAYOUT_DIR/externals/node20_1/bin/corepack"
     fi
 
     if [[ "$INCLUDE_NODE24" == "true" ]]; then
         rm -rf "$LAYOUT_DIR/externals/node24/lib"
-        rm "$LAYOUT_DIR/externals/node24/bin/npm"
-        rm "$LAYOUT_DIR/externals/node24/bin/npx"
-        rm "$LAYOUT_DIR/externals/node24/bin/corepack"
+        rm -f "$LAYOUT_DIR/externals/node24/bin/npm"
+        rm -f "$LAYOUT_DIR/externals/node24/bin/npx"
+        rm -f "$LAYOUT_DIR/externals/node24/bin/corepack"
     fi
 fi
 
