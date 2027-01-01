--- contrib/jemalloc/src/jemalloc.c.orig	2026-12-31 20:08:22 UTC
+++ contrib/jemalloc/src/jemalloc.c
@@ -1022,12 +1022,16 @@ malloc_init_hard_recursible(void) {
 		}
 	}
 
-#if (defined(JEMALLOC_HAVE_PTHREAD_ATFORK) && !defined(JEMALLOC_MUTEX_INIT_CB) \
+#if (defined(JEMALLOC_HAVE_PTHREAD_ATFORK) \
     && !defined(JEMALLOC_ZONE) && !defined(_WIN32)                             \
     && !defined(__native_client__))
+    #ifdef JEMALLOC_MUTEX_INIT_CB
+ 	if (pthread_atfork(NULL, NULL, NULL)
+    #else
 	/* LinuxThreads' pthread_atfork() allocates. */
 	if (pthread_atfork(jemalloc_prefork, jemalloc_postfork_parent,
 	        jemalloc_postfork_child)
+    #endif
 	    != 0) {
 		malloc_write("<jemalloc>: Error in pthread_atfork()\n");
 		if (opt_abort) {
@@ -3306,6 +3310,10 @@ jemalloc_constructor(void) {
 }
 #endif
 
+#ifdef JEMALLOC_MUTEX_INIT_CB
+static volatile pid_t parent = -1;
+#endif
+
 #ifndef JEMALLOC_MUTEX_INIT_CB
 void
 jemalloc_prefork(void)
@@ -3322,6 +3330,7 @@ _malloc_prefork(void)
 	if (!malloc_initialized()) {
 		return;
 	}
+	parent = getpid();
 #endif
 	assert(malloc_initialized());
 
@@ -3399,6 +3408,10 @@ _malloc_postfork(void)
 #ifdef JEMALLOC_MUTEX_INIT_CB
 	if (!malloc_initialized()) {
 		return;
+	}
+	if (getpid() != parent) {
+	    jemalloc_postfork_child();
+	    return;
 	}
 #endif
 	assert(malloc_initialized());
