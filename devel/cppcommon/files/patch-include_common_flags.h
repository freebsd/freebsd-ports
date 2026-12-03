--- include/common/flags.h.orig	2026-02-27 14:10:30 UTC
+++ include/common/flags.h
@@ -12,6 +12,11 @@
 #include <bitset>
 #include <type_traits>
 
+// <sys/param.h> defines a conflicting isset() and that produces an error in Scilab
+#ifdef isset
+#undef isset
+#endif
+
 namespace CppCommon {
 
 //! Enum-based flags false checker
