--- panel-plugin/libacpi.c.orig	2026-12-22 17:54:32 UTC
+++ panel-plugin/libacpi.c
@@ -151,7 +151,7 @@ get_var(int *oid, int nlen)
     case 'I':
         DBG("I:%s%s", name, sep);
         fmt++;
-        val = "";
+        val[0] = '\0';
         while (len >= sizeof(int)) {
             if (*fmt == 'U') {
                 retval = *((unsigned int *)p);
@@ -161,7 +161,8 @@ get_var(int *oid, int nlen)
                 retval = *((int *)p);
                 DBG("x%s%d", val, *(int *)p);
             }
-            val = " ";
+            val[0] = ' ';
+            val[1] = '\0';
             len -= sizeof(int);
             p += sizeof(int);
         }
