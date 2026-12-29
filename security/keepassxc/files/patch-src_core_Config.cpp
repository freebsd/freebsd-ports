--- src/core/Config.cpp.orig	2026-10-21 20:21:09 UTC
+++ src/core/Config.cpp
@@ -550,7 +550,7 @@ void Config::init(const QString& configFileName, const
         QDir().rmdir(QFileInfo(localConfigFileName).absolutePath());
     }
 
-#if defined(Q_OS_LINUX)
+#if defined(Q_OS_UNIX) && !defined(Q_OS_MACOS)
     // Upgrade from previous KeePassXC version which stores its config
     // in ~/.cache on Linux instead of ~/.local/state.
     // Move file to correct location before continuing.
