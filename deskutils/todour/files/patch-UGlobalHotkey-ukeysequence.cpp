--- UGlobalHotkey/ukeysequence.cpp.orig	2016-02-01 23:02:43.000000000 +0300
+++ UGlobalHotkey/ukeysequence.cpp	2026-12-17 17:53:31.578162000 +0300
@@ -122,7 +122,11 @@
     if (seq.count() != 1) {
         throw UException("Wrong key");
     }
+#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
+    AddKey(seq[0].toCombined());
+#else
     AddKey(seq[0]);
+#endif
 }
 
 void UKeySequence::AddKey(int key) {
