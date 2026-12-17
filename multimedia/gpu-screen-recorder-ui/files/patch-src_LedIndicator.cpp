--- src/LedIndicator.cpp.orig	2026-12-11 11:14:15 UTC
+++ src/LedIndicator.cpp
@@ -79,6 +79,7 @@ namespace gsr {
     }
 
     bool LedIndicator::run_gsr_global_hotkeys_set_leds(bool enabled) {
+#ifndef __FreeBSD__
         if(gsr_global_hotkeys_pid > 0) {
             int status;
             if(waitpid(gsr_global_hotkeys_pid, &status, WNOHANG) == 0) {
@@ -113,6 +114,9 @@ namespace gsr {
         } else { // Parent
             return true;
         }
+#else
+        return false;
+#endif
     }
 
     void LedIndicator::update_led(bool new_state) {
