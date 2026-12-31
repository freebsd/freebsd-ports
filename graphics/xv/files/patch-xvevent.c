--- src/xvevent.c.orig	2026-02-27 17:44:50 UTC
+++ src/xvevent.c
@@ -860,7 +860,7 @@ int HandleEvent(XEvent *event, int *donep)
 	debkludge_offy = eHIGH-xwa.height+p_offy;
       }
 
-#if 0
+#if 1
       /* FIXME: if we want to do this, we first have to wait for a configure
        * notify to avoid a race condition because the location might be in-
        * correct if the window manager does placement after managing the window.
