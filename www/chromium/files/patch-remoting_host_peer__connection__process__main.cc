--- remoting/host/peer_connection_process_main.cc.orig	2026-12-22 13:31:19 UTC
+++ remoting/host/peer_connection_process_main.cc
@@ -26,7 +26,7 @@
 #include "base/files/file_descriptor_watcher_posix.h"
 #endif
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include <unistd.h>
 
 #include <memory>
@@ -46,7 +46,7 @@
 
 namespace remoting {
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 namespace {
 
 // Restricts filesystem access of the peer connection process with Landlock.
@@ -95,7 +95,7 @@ bool ApplyLandlockPolicy(int proc_fd) {
 #endif  // BUILDFLAG(IS_LINUX)
 
 int PeerConnectionProcessMain() {
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // SandboxBPF::StartSandbox() opens /proc (and crashes if that fails) unless
   // it is given a file descriptor of /proc. The Landlock policy denies opening
   // /proc, so open it first. The Seccomp-BPF sandbox closes it before
@@ -152,7 +152,7 @@ int PeerConnectionProcessMain() {
     return kInitializationFailed;
   }
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // Engage the multi-threaded Seccomp-BPF sandbox after establishing the
   // initial Mojo IPC connection with the parent process, but before starting
   // the main RunLoop to process untrusted WebRTC peer traffic and remote
