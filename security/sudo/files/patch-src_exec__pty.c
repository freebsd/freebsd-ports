--- src/exec_pty.c.orig	2026-12-29 19:54:32 UTC
+++ src/exec_pty.c
@@ -1503,7 +1503,8 @@ sync_ttysize(struct exec_closure *ec)
 
 	    /* Update pty window size and send command SIGWINCH. */
 	    (void)ioctl(io_fds[SFD_LEADER], IOCTL_REQ_CAST TIOCSWINSZ, &wsize);
-	    killpg(ec->cmnd_pid, SIGWINCH);
+	    if (ec->cmnd_pid != -1)
+		killpg(ec->cmnd_pid, SIGWINCH);
 
 	    /* Update rows/cols. */
 	    ec->rows = wsize.ws_row;
