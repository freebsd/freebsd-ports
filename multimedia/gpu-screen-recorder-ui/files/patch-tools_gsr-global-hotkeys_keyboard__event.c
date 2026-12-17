--- tools/gsr-global-hotkeys/keyboard_event.c.orig	2026-12-11 11:14:15 UTC
+++ tools/gsr-global-hotkeys/keyboard_event.c
@@ -15,6 +15,7 @@
 #include <unistd.h>
 #include <dirent.h>
 #include <poll.h>
+#include <sys/ioctl.h>
 
 /* LINUX */
 #include <linux/input.h>
@@ -230,10 +231,13 @@ static void keyboard_event_process_input
     }
 
     if(extra_data->grabbed) {
+        /* Can't identify our virtual keyboard on FreeBSD (hotplug disabled). */
+#ifndef __FreeBSD__
         if(prev_grabbed && !self->check_grab_lock && (event.type == EV_KEY || event.type == EV_MSC)) {
             self->uinput_written_time_seconds = clock_get_monotonic_seconds();
             self->check_grab_lock = true;
         }
+#endif
 
         /* TODO: What to do on error? */
         if(write(self->uinput_fd, &event, sizeof(event)) != sizeof(event))
