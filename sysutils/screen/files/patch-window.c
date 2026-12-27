--- window.c.orig2026-11-24 23:04:14 UTC
+++ window.c
@@ -121,7 +121,7 @@ struct NewWindow nwin_default = {
       .term       = screenterm,
       .aflag      = false,
       .dynamicaka = true,
-      .flowflag   = FLOW_ON,
+      .flowflag   = FLOW_AUTOFLAG,
       .list_order   = false,
       .list_nested = false,
       .lflag      = 1,
