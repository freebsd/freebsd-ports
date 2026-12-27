--- src/inference/src/os/lin/lin_system_conf.cpp.orig	2026-04-10 00:35:51 UTC
+++ src/inference/src/os/lin/lin_system_conf.cpp
@@ -246,9 +246,8 @@ CPU::CPU() {
         std::map<int, int> sockets;
         int socketId = 0;
         _cores = 0;
-        while (!cpuinfo.eof()) {
-            std::string line;
-            std::getline(cpuinfo, line);
+        std::string line;
+        while (std::getline(cpuinfo, line)) {
             if (line.empty())
                 continue;
             auto delimeter = line.find(':');
@@ -266,6 +265,12 @@ CPU::CPU() {
         }
         _processors = processors.size();
 
+#ifdef __FreeBSD__
+        if (_processors == 0) {
+            _processors = static_cast<int>(sysconf(_SC_NPROCESSORS_ONLN));
+        }
+#endif
+
         _numa_nodes = sockets.size() == 0 ? 1 : sockets.size();
         _sockets = _numa_nodes;
 
