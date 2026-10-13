--- src/arch/festival/festival.cc	2026-09-29 16:51:46 UTC
+++ src/arch/festival/festival.cc
@@ -324,6 +324,12 @@ void festival_lisp_vars(void)
     int major,minor,subminor;
     
     siod_set_lval("libdir",strintern(festival_libdir));
+#ifdef FTSYSCONFDIRC
+    // Where the system-wide festivalvars.scm and festival.scm are
+    siod_set_lval("sysconfdir",strintern(STRINGIZE(FTSYSCONFDIRC)));
+#else
+    siod_set_lval("sysconfdir",strintern(festival_libdir));
+#endif
     if (!streq(FTOSTYPE,""))
 	siod_set_lval("*ostype*",cintern(FTOSTYPE));
     siod_set_lval("festival_version",
@@ -360,9 +366,15 @@ void festival_lisp_vars(void)
 	proclaim_module("mplayeraudio");
     
     // Add etc-dir path and machine specific directory etc/$OSTYPE
+#ifdef FTETCDIRC
+    // ... or the directory, where the machine-specific programs are installed
+    const char *ftetcdir = STRINGIZE(FTETCDIRC) "/";
+    char *etcdir = wstrdup(ftetcdir);
+#else
     char *etcdir = walloc(char,strlen(festival_libdir)+strlen("etc/")+
 			  strlen(FTOSTYPE)+3);
     sprintf(etcdir,"%s/etc/%s/",festival_libdir,FTOSTYPE);
+#endif
     char *etcdircommon = walloc(char,strlen(festival_libdir)+strlen("etc/")+3);
     sprintf(etcdircommon,"%s/etc/",festival_libdir);
     
