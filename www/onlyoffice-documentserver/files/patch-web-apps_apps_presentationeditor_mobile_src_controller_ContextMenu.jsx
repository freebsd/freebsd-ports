--- web-apps/apps/presentationeditor/mobile/src/controller/ContextMenu.jsx.orig	2026-11-25 00:30:00 UTC
+++ web-apps/apps/presentationeditor/mobile/src/controller/ContextMenu.jsx
@@ -114,9 +114,7 @@
         const api = Common.EditorApi.get();
         switch (action) {
             case 'cut':
-                if ( !LocalStorage.getBool("pe-hide-copy-cut-paste-warning") && this.props.canCopy) {
-                    this.showCopyCutPasteModal();
-                }
+                api.Cut();
                 break;
             case 'copy':
                 if (!api.Copy() && !LocalStorage.getBool("pe-hide-copy-cut-paste-warning") && this.props.canCopy) {
@@ -124,9 +122,7 @@
                 }
                 break;
             case 'paste':
-                if ( !LocalStorage.getBool("pe-hide-copy-cut-paste-warning")) {
-                    this.showCopyCutPasteModal();
-                }
+                api.Paste();
                 break;
             case 'viewcomment':
                 Common.Notifications.trigger('viewcomment');
@@ -332,6 +328,18 @@
                     icon: 'icon-copy'
                 });
             }
+            if (isEdit && !locked && !isDisconnected && !isVersionHistoryMode) {
+                if (canCopy && isObject) {
+                    itemsIcon.push({
+                        event: 'cut',
+                        icon: 'icon-cut'
+                    });
+                }
+                itemsIcon.push({
+                    event: 'paste',
+                    icon: 'icon-paste'
+                });
+            }
             if(!isDisconnected && !isVersionHistoryMode) {
                 if (canViewComments && this.isComments) {
                     itemsText.push({
