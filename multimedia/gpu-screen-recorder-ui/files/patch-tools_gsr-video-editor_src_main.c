--- tools/gsr-video-editor/src/main.c.orig	2026-12-22 20:24:14 UTC
+++ tools/gsr-video-editor/src/main.c
@@ -199,9 +199,11 @@ static void use_idle_cpu_priority(void) {
 }
 
 static void use_idle_cpu_priority(void) {
+#ifndef __FreeBSD__
     const struct sched_param param = {0};
     if (sched_setscheduler(0, SCHED_IDLE, &param) != 0)
         fprintf(stderr, "gsr-video-editor: warning: failed to set the cpu priority to idle, error: %s\n", strerror(errno));
+#endif
 }
 
 static void print_usage(const char *program_name) {
