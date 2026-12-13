--- pgms/multi.sh.orig	2025-05-22 04:15:56 UTC
+++ pgms/multi.sh
@@ -14,6 +14,7 @@ ID="@(#)multi.sh:3.4 -- 5/15/91 19:30:24";
 #
 ###############################################################################
 ID="@(#)multi.sh:3.4 -- 5/15/91 19:30:24";
+cd ${TMPDIR}
 instance=1
 sort_src=sort.src
 work_factor=${MULTI_SH_WORK_FACTOR:-1}
