${PREFIX}/etc/cdrdao.conf should be the top conf as ports should not
be invading /etc.

--- dao/main.cc.orig	2026-12-12 08:56:06 UTC
+++ dao/main.cc
@@ -61,15 +61,7 @@ int main(int argc, char **argv)
 
     Settings *settings = new Settings;
 
-    settingsPath = "/etc/cdrdao.conf";
-    if (settings->read(settingsPath) == 0)
-        log_message(3, "Read settings from \"%s\".", settingsPath);
-
-    settingsPath = "/etc/defaults/cdrdao";
-    if (settings->read(settingsPath) == 0)
-        log_message(3, "Read settings from \"%s\".", settingsPath);
-
-    settingsPath = "/etc/default/cdrdao";
+    settingsPath = "%%PREFIX%%/etc/cdrdao.conf";
     if (settings->read(settingsPath) == 0)
         log_message(3, "Read settings from \"%s\".", settingsPath);
 
