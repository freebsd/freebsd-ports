--- src/syscall/exec_freebsd.go.orig	2026-12-04 21:51:27 UTC
+++ src/syscall/exec_freebsd.go
@@ -58,6 +58,22 @@ func forkAndExecInChild(argv0 *byte, argv, envv []*byt
 //
 //go:norace
 func forkAndExecInChild(argv0 *byte, argv, envv []*byte, chroot, dir *byte, attr *ProcAttr, sys *SysProcAttr, pipe int) (pid int, err Errno) {
+	pid, err = forkAndExecInChild1(argv0, argv, envv, chroot, dir, attr, sys, pipe)
+	runtime_AfterFork()
+	return pid, err
+}
+
+// forkAndExecInChild1 implements the body of forkAndExecInChild up to
+// the parent's post-fork path. This is a separate function so we can
+// separate the child's and parent's stack frames if we're using
+// vfork.
+//
+// This is go:noinline because the point is to keep the stack frames
+// of this and forkAndExecInChild separate.
+//
+//go:noinline
+//go:norace
+func forkAndExecInChild1(argv0 *byte, argv, envv []*byte, chroot, dir *byte, attr *ProcAttr, sys *SysProcAttr, pipe int) (pid int, err Errno) {
 	// Declare all variables at top in case any
 	// declarations require heap allocation (e.g., err1).
 	var (
@@ -94,15 +110,18 @@ func forkAndExecInChild(argv0 *byte, argv, envv []*byt
 	// About to call fork.
 	// No more allocation or calls of non-assembly functions.
 	runtime_BeforeFork()
-	r1, _, err1 = RawSyscall(SYS_FORK, 0, 0, 0)
+	if hasRawVforkSyscall {
+		r1, err1 = rawVforkSyscall(SYS_VFORK, 0, 0, 0)
+	} else {
+		r1, _, err1 = RawSyscall(SYS_FORK, 0, 0, 0)
+	}
 	if err1 != 0 {
-		runtime_AfterFork()
+		// Error, we are in the parent; return immediately.
 		return 0, err1
 	}
 
 	if r1 != 0 {
 		// parent; return PID
-		runtime_AfterFork()
 		return int(r1), 0
 	}
 
