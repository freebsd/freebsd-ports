--- src/main.cpp.orig	2026-12-11 11:14:15 UTC
+++ src/main.cpp
@@ -337,6 +337,7 @@ int main(int argc, char **argv) {
     tray->on_hide_ui = [&app]() { app->hide_next_frame(); };
     tray->on_quit = [&app]() { app->exit("exit"); };
 
+#ifndef __FreeBSD__
     // Evacuating from lennart's botnet to XDG (a.k.a. 'the spec that nobody actually follows').
     // TODO: Remove all this garbage related to systemd in 1-2 months and remove the systemd service file as well.
     // This garbage shit is needed because the systemd user daemon isn't always available at xdg autostart o algo
@@ -360,6 +361,7 @@ int main(int argc, char **argv) {
                 gsr::NotificationType::NOTICE, nullptr, gsr::NotificationLevel::INFO);
         }
     }
+#endif
 
     gsr::replace_xdg_autostart_with_current_gsr_type();
 
