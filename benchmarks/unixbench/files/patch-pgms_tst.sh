--- pgms/tst.sh.orig	2025-05-22 04:15:56 UTC
+++ pgms/tst.sh
@@ -2,7 +2,7 @@
 ###############################################################################
 #  The BYTE UNIX Benchmarks - Release 3
 #          Module: tst.sh   SID: 3.4 5/15/91 19:30:24
-#          
+#
 ###############################################################################
 # Bug reports, patches, comments, suggestions should be sent to:
 #
@@ -14,7 +14,7 @@ ID="@(#)tst.sh:3.4 -- 5/15/91 19:30:24";
 #
 ###############################################################################
 ID="@(#)tst.sh:3.4 -- 5/15/91 19:30:24";
-sort > sort.$$ < $1
+sort >sort.$$ < ${UB_TESTDIR}/sort.src
 od sort.$$ | sort -n -k 1 > od.$$
 grep the sort.$$ | tee grep.$$ | wc > wc.$$
 rm sort.$$ grep.$$ od.$$ wc.$$
