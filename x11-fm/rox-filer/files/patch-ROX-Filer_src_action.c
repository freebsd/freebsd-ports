--- ROX-Filer/src/action.c.orig
+++ ROX-Filer/src/action.c
@@ -30,6 +30,7 @@
 #include <errno.h>
 #include <signal.h>
 #include <sys/time.h>
+#include <poll.h>
 #include <utime.h>
 #include <stdarg.h>
 
@@ -647,22 +648,19 @@
 /* If the parent has sent any flag toggles, read them */
 static void check_flags(void)
 {
-	fd_set 	set;
+	struct pollfd pfd;
 	int	got;
 	char	retval;
-	struct timeval tv;
 
-	FD_ZERO(&set);
-
 	while (1)
 	{
-		FD_SET(from_parent, &set);
-		tv.tv_sec = 0;
-		tv.tv_usec = 0;
-		got = select(from_parent + 1, &set, NULL, NULL, &tv);
+		pfd.fd = from_parent;
+		pfd.events = POLLIN;
+		pfd.revents = 0;
+		got = poll(&pfd, 1, 0);
 
 		if (got == -1)
-			g_error("select() failed: %s\n", g_strerror(errno));
+			g_error("poll() failed: %s\n", g_strerror(errno));
 		else if (!got)
 			return;
 
