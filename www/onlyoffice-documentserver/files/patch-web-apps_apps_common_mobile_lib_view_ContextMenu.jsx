--- web-apps/apps/common/mobile/lib/view/ContextMenu.jsx.orig	2026-11-25 00:30:00 UTC
+++ web-apps/apps/common/mobile/lib/view/ContextMenu.jsx
@@ -38,6 +38,9 @@
 import { f7 } from 'framework7-react';
 import { useTranslation } from 'react-i18next';
 import SvgIcon from '@common/lib/component/SvgIcon';
+import '@common-icons/icon-copy.svg';
+import '@common-icons/icon-cut.svg';
+import '@common-icons/icon-paste.svg';
 
 const idContextMenuElement = "idx-context-menu-popover";
 
