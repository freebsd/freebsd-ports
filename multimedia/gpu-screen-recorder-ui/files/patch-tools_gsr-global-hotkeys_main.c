--- tools/gsr-global-hotkeys/main.c.orig	2026-12-22 20:24:14 UTC
+++ tools/gsr-global-hotkeys/main.c
@@ -102,13 +102,6 @@
             return 1;
         }
 
-        if(geteuid() != 0) {
-            if(setuid(0) == -1) {
-                fprintf(stderr, "gsr-global-hotkeys error: failed to change user to root, global hotkeys will not work. Make sure gsr-global-hotkeys is installed properly (with admin file capability)\n");
-                return 1;
-            }
-        }
-
         const bool success = set_leds(led_name, led_enabled);
         setuid(user_id);
 
@@ -124,19 +117,13 @@
         return 1;
     }
 
-    if(geteuid() != 0) {
-        if(setuid(0) == -1) {
-            fprintf(stderr, "gsr-global-hotkeys error: failed to change user to root, global hotkeys will not work. Make sure gsr-global-hotkeys has setuid capability and your root user is enabled and gsr-global-hotkeys is installed to a location mounted without nosuid\n");
-            return 1;
-        }
-    }
-
     if(!try_lock_single_instance()) {
         fprintf(stderr, "gsr-global-hotkeys error: gsr-global-hotkeys is already running\n");
         setuid(user_id);
         return 1;
     }
 
+    // Needs access to /dev/input and /dev/uinput, see pkg-message.
     keyboard_event keyboard_ev;
     if(!keyboard_event_init(&keyboard_ev, grab_type != KEYBOARD_GRAB_TYPE_NO_GRAB, grab_type)) {
         fprintf(stderr, "gsr-global-hotkeys error: failed to setup hotplugging and no keyboard input devices were found\n");
