--- src/runtime/sys_freebsd_arm64.s.orig	2026-12-04 21:51:27 UTC
+++ src/runtime/sys_freebsd_arm64.s
@@ -52,7 +52,7 @@ TEXT runtime·sys_umtx_op(SB),NOSPLIT,$0
 TEXT runtime·sys_umtx_op(SB),NOSPLIT,$0
 	MOVD	addr+0(FP), R0
 	MOVW	mode+8(FP), R1
-	MOVW	val+12(FP), R2
+	MOVWU	val+12(FP), R2
 	MOVD	uaddr1+16(FP), R3
 	MOVD	ut+24(FP), R4
 	MOVD	$SYS__umtx_op, R8
