--- OgreMain/src/OgreDefaultWorkQueueStandard.cpp.orig	2026-10-14 18:25:01 UTC
+++ OgreMain/src/OgreDefaultWorkQueueStandard.cpp
@@ -50,7 +50,7 @@ static void set_current_thread_name(std::string name)
     pthread_setname_np(pthread_self(), name.c_str());
 
 #elif defined(__FreeBSD__)
-    pthread_set_name_np(pthread_self(), name.c_str());
+    pthread_setname_np(pthread_self(), name.c_str());
 
 #elif defined(__NetBSD__)
     pthread_setname_np(pthread_self(), "%s", (void*)name.c_str());
