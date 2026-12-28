--- Src/Builtins/rlimits.c.orig	2026-12-18 00:00:00 UTC
+++ Src/Builtins/rlimits.c
@@ -183,6 +183,10 @@ static const resinfo_T known_resources[] = {
     {RLIMIT_NOVMON, "vnodemonitors", ZLIMTYPE_NUMBER, 1,
 		'N', "open vnode monitors"},
 # endif
+# ifdef RLIMIT_VMM		/* FreeBSD 15+ */
+    {RLIMIT_VMM, "virtualmachines", ZLIMTYPE_NUMBER, 1,
+		'V', "virtual machines"},
+# endif
 };
 
 /* resinfo[RLIMIT_XXX] points to the corresponding entry
