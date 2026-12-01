--- web-apps/apps/documenteditor/mobile/src/controller/Main.jsx.orig	2026-11-25 00:30:00 UTC
+++ web-apps/apps/documenteditor/mobile/src/controller/Main.jsx
@@ -1207,8 +1207,7 @@
                 storeAppOptions.canComments && this.api.asc_setRestriction(Asc.c_oAscRestrictionType.OnlyComments);
                 storeAppOptions.canFillForms && this.api.asc_setRestriction(Asc.c_oAscRestrictionType.OnlyForms);
             } else {
-                // this.api.asc_setRestriction(Asc.c_oAscRestrictionType.None);
-                this.api.asc_setRestriction(Asc.c_oAscRestrictionType.View);
+                this.api.asc_setRestriction(storeAppOptions.isViewer ? Asc.c_oAscRestrictionType.View : Asc.c_oAscRestrictionType.None);
             }
         }
     };
