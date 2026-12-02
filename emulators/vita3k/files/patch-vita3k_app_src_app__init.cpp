--- vita3k/app/src/app_init.cpp.orig	2026-11-26 04:54:07 UTC
+++ vita3k/app/src/app_init.cpp
@@ -71,8 +71,9 @@
 #include <SDL3/SDL_system.h>
 #endif
 
-#ifdef __linux__
+#if defined(__linux__) || defined(__FreeBSD__)
 #include <pwd.h>
+#include <unistd.h>
 #endif
 
 #include <algorithm>
@@ -283,6 +284,8 @@ bool init_paths(Root &root_paths) {
     } else {
         portable_path = exe_path / "portable";
     }
+#else
+    fs::path portable_path = ""; // Portable mode is not available on this platform
 #endif
 
     if (fs::is_directory(portable_path)) {
@@ -330,7 +333,7 @@ bool init_paths(Root &root_paths) {
         root_paths.set_patch_path(exe_path / "patch");
         root_paths.set_cheat_path(exe_path / "cheats");
 
-#if defined(__linux__)
+#if defined(__linux__) || defined(__FreeBSD__)
         // XDG Data Dirs.
         char home_path[PATH_MAX] = {};
         auto env_home = getenv("HOME");
@@ -447,7 +450,7 @@ bool init(EmuEnvState &state, Config &cfg, const Root 
 
     // Here any path can be used since they are all the same in windows/macos
     LOG_INFO("Base path: {}", state.static_assets_path);
-#if defined(__linux__) && !defined(__ANDROID__)
+#if (defined(__linux__) || defined(__FreeBSD__)) && !defined(__ANDROID__)
     LOG_INFO("Static assets path: {}", state.static_assets_path);
     LOG_INFO("Shared path: {}", state.shared_path);
     LOG_INFO("Log path: {}", state.log_path);
