--- src/python/pybind11_libdar.cpp.orig	2027-01-02 11:44:55 UTC
+++ src/python/pybind11_libdar.cpp
@@ -56,9 +56,20 @@ PYBIND11_MODULE(libdar, mod)
 
 #ifdef MUTEX_WORKS
     mod
+#ifdef __FreeBSD__
+	// pthread_t is a pointer to an incomplete type, which pybind11 cannot
+	// bind; take the integer returned by threading.get_ident() instead
+	.def("cancel_thread",
+	     [](unsigned long tid, bool immediate, libdar::U_64 flag) { libdar::cancel_thread((pthread_t)tid, immediate, flag); })
+	.def("cancel_status",
+	     [](unsigned long tid) { return libdar::cancel_status((pthread_t)tid); })
+	.def("cancel_clear",
+	     [](unsigned long tid) { return libdar::cancel_clear((pthread_t)tid); })
+#else
 	.def("cancel_thread", &libdar::cancel_thread)
 	.def("cancel_status", &libdar::cancel_status)
 	.def("cancel_clear", &libdar::cancel_clear)
+#endif
 	.def("get_thread_count", &libdar::get_thread_count);
 #endif
 
