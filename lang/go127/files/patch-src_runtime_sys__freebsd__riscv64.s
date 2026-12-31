--- src/runtime/sys_freebsd_riscv64.s.orig	2026-12-04 21:51:27 UTC
+++ src/runtime/sys_freebsd_riscv64.s
@@ -51,7 +51,7 @@ TEXT runtime·sys_umtx_op(SB),NOSPLIT,$0
 TEXT runtime·sys_umtx_op(SB),NOSPLIT,$0
 	MOV	addr+0(FP), A0
 	MOVW	mode+8(FP), A1
-	MOVW	val+12(FP), A2
+	MOVWU	val+12(FP), A2
 	MOV	uaddr1+16(FP), A3
 	MOV	ut+24(FP), A4
 	MOV	$SYS__umtx_op, T0
