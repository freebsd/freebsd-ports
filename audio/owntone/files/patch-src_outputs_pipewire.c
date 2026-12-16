--- src/outputs/pipewire.c.orig	2026-11-10 17:41:11 UTC
+++ src/outputs/pipewire.c
@@ -2486,7 +2486,7 @@ static int
 }
 
 static int
-pipewire_init(void)
+local_pipewire_init(void)
 {
   struct output_device *device;
   cfg_t *cfg_audio;
@@ -2683,7 +2683,7 @@ static void
 }
 
 static void
-pipewire_deinit(void)
+local_pipewire_deinit(void)
 {
   pipewire_free();
   pwsink_free();
@@ -2697,8 +2697,8 @@ struct output_definition output_pipewire =
   .type             = OUTPUT_TYPE_PIPEWIRE,
   .priority         = 3,
   .disabled         = 0,
-  .init             = pipewire_init,
-  .deinit           = pipewire_deinit,
+  .init             = local_pipewire_init,
+  .deinit           = local_pipewire_deinit,
   .device_start     = pipewire_device_start,
   .device_stop      = pipewire_device_stop,
   .device_flush     = pipewire_device_flush,
