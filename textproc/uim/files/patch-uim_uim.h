--- uim/uim.h.orig	2026-12-12 06:05:46 UTC
+++ uim/uim.h
@@ -549,7 +549,7 @@ struct uim_code_converter {
  *
  * @return 0 on success, otherwise -1
  */
-int
+long
 uim_init(void);
 
 /**
