--- renderdoc/os/posix/bsd/bsd_hook.cpp.orig
+++ renderdoc/os/posix/bsd/bsd_hook.cpp
@@ -148,6 +148,13 @@
   return execve(pathname, arglist.data(), environ);
 }
 
+__attribute__((visibility("default"))) int execlp(const char *pathname, const char *arg, ...)
+{
+  GET_EXECL_PARAMS(false);
+
+  return execvpe(pathname, arglist.data(), environ);
+}
+
 __attribute__((visibility("default"))) int execle(const char *pathname, const char *arg, ...)
 {
   GET_EXECL_PARAMS(true);
@@ -155,10 +162,22 @@
   return execve(pathname, arglist.data(), envp);
 }
 
+__attribute__((visibility("default"))) int execlpe(const char *pathname, const char *arg, ...)
+{
+  GET_EXECL_PARAMS(true);
+
+  return execvpe(pathname, arglist.data(), envp);
+}
+
 __attribute__((visibility("default"))) int execv(const char *pathname, char *const argv[])
 {
   return execve(pathname, argv, environ);
 }
+
+__attribute__((visibility("default"))) int execvp(const char *pathname, char *const argv[])
+{
+  return execvpe(pathname, argv, environ);
+}
 #endif
 
 __attribute__((visibility("default"))) int execve(const char *pathname, char *const argv[],
