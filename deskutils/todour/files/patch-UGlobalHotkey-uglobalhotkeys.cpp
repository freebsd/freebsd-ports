--- UGlobalHotkey/uglobalhotkeys.cpp.orig	2016-02-01 23:02:43.000000000 +0300
+++ UGlobalHotkey/uglobalhotkeys.cpp	2026-12-17 17:53:31.583290000 +0300
@@ -42,6 +42,7 @@
 #endif
 
 void UGlobalHotkeys::registerHotkey(const UKeySequence& keySeq, size_t id) {
+    Q_UNUSED(id);
     if (keySeq.Size() == 0) {
         throw UException("Empty hotkeys");
     }
@@ -101,6 +102,7 @@
 }
 
 void UGlobalHotkeys::unregisterHotkey(size_t id) {
+    Q_UNUSED(id);
     #if defined(Q_OS_WIN) || defined(Q_OS_LINUX)
     Q_ASSERT(Registered.find(id) != Registered.end() && "Unregistered hotkey");
     #endif
