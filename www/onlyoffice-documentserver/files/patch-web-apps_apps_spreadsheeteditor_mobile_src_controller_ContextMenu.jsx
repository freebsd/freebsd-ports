--- web-apps/apps/spreadsheeteditor/mobile/src/controller/ContextMenu.jsx.orig	2026-11-25 00:30:00 UTC
+++ web-apps/apps/spreadsheeteditor/mobile/src/controller/ContextMenu.jsx
@@ -165,9 +165,7 @@
 
         switch (action) {
             case 'cut':
-                if (!LocalStorage.getBool("sse-hide-copy-cut-paste-warning") && this.props.canCopy) {
-                    this.showCopyCutPasteModal();
-                }
+                api.asc_Cut();
                 break;
             case 'copy':
                 if (!api.asc_Copy() && !LocalStorage.getBool("sse-hide-copy-cut-paste-warning") && this.props.canCopy) {
@@ -175,9 +173,7 @@
                 }
                 break;
             case 'paste':
-                if (!LocalStorage.getBool("sse-hide-copy-cut-paste-warning")) {
-                    this.showCopyCutPasteModal();
-                }
+                api.asc_Paste();
                 break;
             case 'viewcomment':
                 Common.Notifications.trigger('viewcomment');
@@ -330,7 +326,7 @@
             }
             return this.sortMenuItems(items);
         } else {
-            const {canViewComments, canCoAuthoring, canComments, isResolvedComments} = this.props;
+            const {canViewComments, canCoAuthoring, canComments, isResolvedComments, canCopy} = this.props;
 
             const isCanFillHandle = api.asc_canFillHandle();
 
@@ -357,6 +353,19 @@
                     icon: 'icon-copy'
                 });
     
+                if (isEdit && !isDisconnected && !isVersionHistoryMode) {
+                    if (canCopy) {
+                        itemsIcon.push({
+                            event: 'cut',
+                            icon: 'icon-cut'
+                        });
+                    }
+                    itemsIcon.push({
+                        event: 'paste',
+                        icon: 'icon-paste'
+                    });
+                }
+
                 if (iscellmenu && hyperlink && !isMultiselect) {
                     itemsText.push({
                         caption: _t.menuOpenLink,
