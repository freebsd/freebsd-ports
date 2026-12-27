--- src/burn/drv/gba/gbappu_worker.h.orig	2026-12-15 05:04:43 UTC
+++ src/burn/drv/gba/gbappu_worker.h
@@ -2461,9 +2461,11 @@ static void* ppu_worker_thread(void* arg)
 {
 	ppu_worker_t* worker = (ppu_worker_t*)arg;
 
-#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) \
+#if defined(__APPLE__) || defined(__OpenBSD__) \
  || defined(__NetBSD__) || defined(__DragonFly__)
 	pthread_setname_np("FBNeo-GBA-PPU");
+#elif defined(FreeBSD)
+	pthread_setname_np(pthread_self(),"FBNeo-GBA-PPU");
 #endif
 
 	for (;;) {
