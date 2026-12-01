--- web-apps/apps/documenteditor/mobile/src/lib/patch.jsx.orig	2026-11-25 00:30:00 UTC
+++ web-apps/apps/documenteditor/mobile/src/lib/patch.jsx
@@ -33,6 +33,36 @@
  * SPDX-License-Identifier: AGPL-3.0-only
  */
 
+import React, { Fragment } from 'react';
+import { Link } from 'framework7-react';
+import { Device } from '../../../../common/mobile/utils/device';
+import SvgIcon from '@common/lib/component/SvgIcon';
+import IconUndoIos from '@common-ios-icons/icon-undo.svg?ios';
+import IconUndoRtlIos from '@common-ios-icons/icon-undo-rtl.svg?ios';
+import IconRedoIos from '@common-ios-icons/icon-redo.svg?ios';
+import IconRedoRtlIos from '@common-ios-icons/icon-redo-rtl.svg?ios';
+import IconUndoAndroid from '@common-android-icons/icon-undo.svg';
+import IconUndoRtlAndroid from '@common-android-icons/icon-undo-rtl.svg';
+import IconRedoAndroid from '@common-android-icons/icon-redo.svg';
+import IconRedoRtlAndroid from '@common-android-icons/icon-redo-rtl.svg';
+
+const getUndoRedo = ({disabledUndo, disabledRedo, onUndoClick, onRedoClick}) => {
+    const isRtl = Common.Locale.isCurrentLangRtl;
+    const undoIcon = Device.ios ? (isRtl ? IconUndoRtlIos : IconUndoIos) : (isRtl ? IconUndoRtlAndroid : IconUndoAndroid);
+    const redoIcon = Device.ios ? (isRtl ? IconRedoRtlIos : IconRedoIos) : (isRtl ? IconRedoRtlAndroid : IconRedoAndroid);
+
+    return (
+        <Fragment>
+            <Link iconOnly className={disabledUndo ? 'disabled' : ''} href={false} onClick={onUndoClick}>
+                <SvgIcon symbolId={undoIcon.id} className={'icon icon-svg'} />
+            </Link>
+            <Link iconOnly className={disabledRedo ? 'disabled' : ''} href={false} onClick={onRedoClick}>
+                <SvgIcon symbolId={redoIcon.id} className={'icon icon-svg'} />
+            </Link>
+        </Fragment>
+    );
+};
+
 const EditorUIController = () => {
     return null
 };
@@ -49,9 +79,7 @@
 EditorUIController.initEditorStyles = () => null;
 EditorUIController.initFocusObjects = () => null;
 EditorUIController.initTableTemplates = () => null;
-EditorUIController.ContextMenu = {
-    mapMenuItems: () => [],
-    handleMenuItemClick: () => true,
-};
+
+EditorUIController.getUndoRedo = getUndoRedo;
 
 export default EditorUIController;
