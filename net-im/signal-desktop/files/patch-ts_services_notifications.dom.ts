--- ts/services/notifications.dom.ts.orig	2026-12-15 16:13:22 UTC
+++ ts/services/notifications.dom.ts
@@ -276,7 +276,7 @@ export class NotificationService {
       this.#lastShown = { notification: null, data };
     } else {
       const notification = new window.Notification(title, {
-        body: OS.isLinux() ? filterNotificationBody(body) : body,
+        body: (OS.isLinux() || OS.isFreeBSD()) ? filterNotificationBody(body) : body,
         icon: iconUrl ?? undefined,
         silent: true,
         tag: messageId,
