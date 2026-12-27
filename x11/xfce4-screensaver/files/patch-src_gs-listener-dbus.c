--- src/gs-listener-dbus.c.orig	2026-12-22 16:53:26 UTC
+++ src/gs-listener-dbus.c
@@ -96,6 +96,10 @@ struct GSListenerDBusPrivate {
     gboolean have_logind;
 #endif
 
+#ifdef WITH_CONSOLE_KIT
+    guint32 ck_throttle_cookie;
+#endif
+
     int sleep_inhibitor;
 };
 
@@ -1463,8 +1467,9 @@ listener_dbus_handle_system_message (DBusConnection *c
     g_return_val_if_fail (connection != NULL, DBUS_HANDLER_RESULT_NOT_YET_HANDLED);
     g_return_val_if_fail (message != NULL, DBUS_HANDLER_RESULT_NOT_YET_HANDLED);
 
-#if defined(WITH_SYSTEMD) || defined(WITH_ELOGIND)
     GSListenerDBus *listener = GS_LISTENER_DBUS (user_data);
+
+#if defined(WITH_SYSTEMD) || defined(WITH_ELOGIND)
     if (listener->priv->have_logind) {
         if (dbus_message_is_signal (message, LOGIND_SESSION_INTERFACE, "Unlock")) {
             if (_listener_dbus_message_path_is_our_session (listener, message)) {
