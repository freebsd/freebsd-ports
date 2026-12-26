--- src/syscall/syscall_freebsd_riscv64.go.orig	2026-12-04 21:51:27 UTC
+++ src/syscall/syscall_freebsd_riscv64.go
@@ -45,3 +45,9 @@ func Syscall9(num, a1, a2, a3, a4, a5, a6, a7, a8, a9 
 }
 
 func Syscall9(num, a1, a2, a3, a4, a5, a6, a7, a8, a9 uintptr) (r1, r2 uintptr, err Errno)
+
+const hasRawVforkSyscall = false
+
+func rawVforkSyscall(trap, a1, a2, a3 uintptr) (r1 uintptr, err Errno) {
+	panic("not implemented")
+}
