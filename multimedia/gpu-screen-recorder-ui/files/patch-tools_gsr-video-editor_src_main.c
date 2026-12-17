--- tools/gsr-video-editor/src/main.c.orig	2026-12-11 11:14:15 UTC
+++ tools/gsr-video-editor/src/main.c
@@ -173,9 +173,11 @@ static void use_idle_cpu_priority(void) {
 }
 
 static void use_idle_cpu_priority(void) {
+#ifndef __FreeBSD__
     const struct sched_param param = {0};
     if (sched_setscheduler(0, SCHED_IDLE, &param) != 0)
         fprintf(stderr, "gsr-video-editor: warning: failed to set the cpu priority to idle, error: %s\n", strerror(errno));
+#endif
 }
 
 static void print_usage(const char *program_name) {
