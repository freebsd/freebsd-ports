--- todotxt.cpp.orig	2026-12-17 17:45:15.713532000 +0300
+++ todotxt.cpp	2026-12-17 17:53:31.590793000 +0300
@@ -70,7 +70,7 @@
 
       if(settings.value(SETTINGS_THRESHOLD_LABELS).toBool()){
           // Get all active tags with either a @ or a + sign infront of them, as they can be used for thresholds
-          foreach (auto line, todo) {
+          for (const auto &line : todo) {
               if(line.startsWith("x ")){
                   continue; // Inactive so we don't care
               } else {
--- todotxt.cpp.orig 2026-12-15 20:41:14 UTC
+++ todotxt.cpp
@@ -540,7 +540,9 @@
         return;

     QTextStream in(&file);
+#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
     in.setCodec("UTF-8");
+#endif
     while (!in.atEnd()) {
         QString line = in.readLine();
         if(settings.value(SETTINGS_REMOVE_DOUBLETS,DEFAULT_REMOVE_DOUBLETS).toBool()){
@@ -566,7 +568,9 @@
          return;

         QTextStream out(&file);
+#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
         out.setCodec("UTF-8");
+#endif
         for(unsigned int i = 0;	i<content.size(); i++)
             out << content.at(i) << "\n";
