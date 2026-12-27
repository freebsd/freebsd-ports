--- src/App.cpp.orig	2026-12-22 20:24:14 UTC
+++ src/App.cpp
@@ -28,6 +28,7 @@
 #include <string.h>
 #include <assert.h>
 #include <sys/wait.h>
+#include <signal.h>
 #include <limits.h>
 #include <fcntl.h>
 #include <poll.h>
@@ -516,6 +517,7 @@ namespace gsr {
         desktop_environment->start();
         update_led_indicator_after_settings_change();
 
+#ifndef __FreeBSD__
         gsr_game_tracker_process_id = launch_gsr_game_tracker(&gsr_game_tracker_process_output_fd);
         if(gsr_game_tracker_process_id > 0) {
             const int fdl = fcntl(gsr_game_tracker_process_output_fd, F_GETFL);
@@ -526,6 +528,7 @@ namespace gsr {
         } else {
             fprintf(stderr, "Warning: failed to launch gsr-game-tracker. The feature to start replay when a game starts will not work\n");
         }
+#endif
 
         ui = create_ui();
     }
