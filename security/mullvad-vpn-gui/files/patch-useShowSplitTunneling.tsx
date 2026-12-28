--- desktop/packages/mullvad-vpn/src/renderer/components/views/settings/hooks/useShowSplitTunneling.tsx.orig	2026-11-13 00:00:00 UTC
+++ desktop/packages/mullvad-vpn/src/renderer/components/views/settings/hooks/useShowSplitTunneling.tsx
@@ -1,6 +1,3 @@
-import { useUserInterfaceIsMacOs13OrNewer } from '../../../../redux/hooks';
-
 export const useShowSplitTunneling = () => {
-  const { isMacOs13OrNewer } = useUserInterfaceIsMacOs13OrNewer();
-  return window.env.platform !== 'darwin' || isMacOs13OrNewer;
+  return false;
 };
