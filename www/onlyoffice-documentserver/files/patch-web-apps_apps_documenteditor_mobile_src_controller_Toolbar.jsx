--- web-apps/apps/documenteditor/mobile/src/controller/Toolbar.jsx.orig	2026-11-25 00:30:00 UTC
+++ web-apps/apps/documenteditor/mobile/src/controller/Toolbar.jsx
@@ -60,7 +60,9 @@
     const disabledControls = storeToolbarSettings.disabledControls;
     const disabledEditControls = storeToolbarSettings.disabledEditControls;
     const disabledSettings = storeToolbarSettings.disabledSettings;
-    const showEditDocument = !appOptions.isEdit && appOptions.canEdit && appOptions.canRequestEditRights;
+    const canLeaveViewer = isViewer && appOptions.isEdit && !disabledSettings && !isDisconnected &&
+        (!appOptions.isProtected || appOptions.typeProtection === Asc.c_oAscEDocProtect.TrackedChanges);
+    const showEditDocument = canLeaveViewer || (!appOptions.isEdit && appOptions.canEdit && appOptions.canRequestEditRights);
     const storeDocumentInfo = props.storeDocumentInfo;
     const docExt = storeDocumentInfo.dataDoc ? storeDocumentInfo.dataDoc.fileType : '';
     const docTitle = storeDocumentInfo.dataDoc ? storeDocumentInfo.dataDoc.title : '';
@@ -290,7 +292,7 @@
     };
 
     const onEditDocument = () => {
-        Common.Gateway.requestEditRights();
+        canLeaveViewer ? turnOffViewerMode() : Common.Gateway.requestEditRights();
     };
 
     const turnOnViewerMode = () => {
@@ -301,6 +303,15 @@
         appOptions.changeViewerMode(true);
         api.asc_addRestriction(Asc.c_oAscRestrictionType.View);
         Common.Notifications.trigger('draw:stop');
+    }
+
+    const turnOffViewerMode = () => {
+        const api = Common.EditorApi.get();
+
+        f7.popover.close('.document-menu.modal-in', false);
+
+        appOptions.changeViewerMode(false);
+        api.asc_removeRestriction(Asc.c_oAscRestrictionType.View);
     }
 
     const changeMobileView = () => {
