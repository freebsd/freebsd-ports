--- ci/funs.sh.orig	2026-12-18 14:01:59 UTC
+++ ci/funs.sh
@@ -128,13 +128,14 @@ nimBuildCsourcesIfNeeded(){
       else
         # Note: using git tags would allow fetching just what's needed, unlike git hashes, e.g.
         # via `git clone -q --depth 1 --branch $tag $nim_csourcesUrl`.
-        echo_run git clone -q --depth 1 -b $nim_csourcesBranch \
-            $nim_csourcesUrl "$nim_csourcesDir"
+        # echo_run git clone -q --depth 1 -b $nim_csourcesBranch \
+        #     $nim_csourcesUrl "$nim_csourcesDir"
         # old `git` versions don't support -C option, using `cd` explicitly:
-        echo_run cd "$nim_csourcesDir"
-        echo_run git checkout $nim_csourcesHash
-        echo_run cd "$OLDPWD"
+        # echo_run cd "$nim_csourcesDir"
+        # echo_run git checkout $nim_csourcesHash
+        # echo_run cd "$OLDPWD"
         # if needed we could also add: `git reset --hard $nim_csourcesHash`
+        echo "$nim_csourcesDir does not exist!"
       fi
       _nimBuildCsourcesIfNeeded "$@"
     fi
