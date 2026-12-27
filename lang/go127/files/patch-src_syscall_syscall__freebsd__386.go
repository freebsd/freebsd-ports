--- src/syscall/syscall_freebsd_386.go.orig	2026-12-04 21:51:27 UTC
+++ src/syscall/syscall_freebsd_386.go
@@ -51,3 +51,7 @@ func Syscall9(num, a1, a2, a3, a4, a5, a6, a7, a8, a9 
 }
 
 func Syscall9(num, a1, a2, a3, a4, a5, a6, a7, a8, a9 uintptr) (r1, r2 uintptr, err Errno) // sic
+
+const hasRawVforkSyscall = true
+
+func rawVforkSyscall(trap, a1, a2, a3 uintptr) (r1 uintptr, err Errno)
