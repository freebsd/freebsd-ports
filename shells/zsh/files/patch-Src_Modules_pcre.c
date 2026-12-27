From https://github.com/zsh-users/zsh/commit/3702a0ff84f6d1abd48180954445a5be3d0082ff

55380: workaround for newer PCRE headers which have a name clash with an ncurses macro

--- Src/Modules/pcre.c.orig	2026-12-18 17:52:28 UTC
+++ Src/Modules/pcre.c
@@ -35,6 +35,9 @@
 
 /**/
 #if defined(HAVE_PCRE2_COMPILE_8) && defined(HAVE_PCRE2_H)
+
+#undef newline /* may be defined in term.h, used as parameter in pcre2.h */
+
 #define PCRE2_CODE_UNIT_WIDTH 8
 #include <pcre2.h>
 
@@ -74,13 +77,13 @@ bin_pcre_compile(char *nam, char **args, Options ops, 
     int pcre_error;
     PCRE2_SIZE pcre_offset;
     char *target;
-    
+
     if (OPT_ISSET(ops, 'a')) pcre_opts |= PCRE2_ANCHORED;
     if (OPT_ISSET(ops, 'i')) pcre_opts |= PCRE2_CASELESS;
     if (OPT_ISSET(ops, 'm')) pcre_opts |= PCRE2_MULTILINE;
     if (OPT_ISSET(ops, 'x')) pcre_opts |= PCRE2_EXTENDED;
     if (OPT_ISSET(ops, 's')) pcre_opts |= PCRE2_DOTALL;
-    
+
     if (zpcre_utf8_enabled())
 	pcre_opts |= PCRE2_UTF;
 
@@ -103,7 +106,7 @@ bin_pcre_compile(char *nam, char **args, Options ops, 
 	zwarnnam(nam, "error in regex: %s", buffer);
 	return 1;
     }
-    
+
     return 0;
 }
 
@@ -124,7 +127,7 @@ bin_pcre_study(char *nam, UNUSED(char **args), UNUSED(
 	    return 1;
 	}
     }
-    
+
     return 0;
 }
 
@@ -333,7 +336,7 @@ bin_pcre_match(char *nam, char **args, Options ops, UN
     else {
 	zwarnnam(nam, "error in pcre2_match [%d]", ret);
     }
-    
+
     if (pcre_mdata)
 	pcre2_match_data_free(pcre_mdata);
     zsfree(plaintext);
