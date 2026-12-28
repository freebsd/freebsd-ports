--- desktop/packages/mullvad-vpn/src/shared/notifications/error.tsx.orig	2026-11-13 00:00:00 UTC
+++ desktop/packages/mullvad-vpn/src/shared/notifications/error.tsx
@@ -109,11 +109,6 @@
               'notifications',
               'Unable to block all network traffic. Try temporarily disabling any third-party antivirus or security software or send a problem report.',
             );
-          case 'linux':
-            return messages.pgettext(
-              'notifications',
-              'Unable to block all network traffic. Try updating your kernel or send a problem report.',
-            );
         }
       }
 
@@ -159,11 +154,6 @@
                 'notifications',
                 'Unable to apply firewall rules. Try temporarily disabling any third-party antivirus or security software.',
               );
-            case 'linux':
-              return messages.pgettext(
-                'notifications',
-                'Unable to apply firewall rules. Try updating your kernel.',
-              );
             default:
               return messages.pgettext('notifications', 'Unable to apply firewall rules.');
           }
@@ -252,18 +242,7 @@
   private getActions(errorState: ErrorStateDetails): InAppNotificationAction | void {
     const platform = process.platform ?? window.env.platform;
 
-    if (errorState.cause === ErrorStateCause.setFirewallPolicyError && platform === 'linux') {
-      return {
-        type: 'troubleshoot-dialog',
-        troubleshoot: {
-          details: messages.pgettext('troubleshoot', 'This might be caused by an outdated kernel.'),
-          steps: [
-            messages.pgettext('troubleshoot', 'Update your kernel.'),
-            messages.pgettext('troubleshoot', 'Make sure you have NF tables support.'),
-          ],
-        },
-      };
-    } else if (errorState.cause === ErrorStateCause.setDnsError) {
+    if (errorState.cause === ErrorStateCause.setDnsError) {
       const troubleshootSteps = [];
       if (platform === 'darwin') {
         troubleshootSteps.push(
