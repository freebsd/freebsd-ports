--- web-apps/apps/documenteditor/mobile/src/controller/ContextMenu.jsx.orig	2026-11-25 00:30:00 UTC
+++ web-apps/apps/documenteditor/mobile/src/controller/ContextMenu.jsx
@@ -128,16 +128,14 @@
         const api = Common.EditorApi.get();
         switch (action) {
             case 'cut':
-                if ( !LocalStorage.getBool("de-hide-copy-cut-paste-warning") && this.props.canCopy )
-                    this.showCopyCutPasteModal();
+                api.Cut();
                 break;
             case 'copy':
                 if (!api.Copy() && !LocalStorage.getBool("de-hide-copy-cut-paste-warning") && this.props.canCopy )
                     this.showCopyCutPasteModal();
                 break;
             case 'paste':
-                if ( !LocalStorage.getBool("de-hide-copy-cut-paste-warning") )
-                    this.showCopyCutPasteModal();
+                api.Paste();
                 break;
             case 'viewcomment':
                 Common.Notifications.trigger('viewcomment');
@@ -371,7 +369,7 @@
                     });
                 }
 
-                if (canFillForms && canCopy && !locked && (!isViewer || isForm) && isAllowedEditing) {
+                if (canFillForms && !locked && (!isViewer || isForm) && isAllowedEditing) {
                     itemsIcon.push({
                         event: 'paste',
                         icon: 'icon-paste'
