--- src/syscall/asm_freebsd_amd64.s.orig	2026-12-23 15:40:48 UTC
+++ src/syscall/asm_freebsd_amd64.s
@@ -0,0 +1,31 @@
+// Copyright 2026 The Go Authors. All rights reserved.
+// Use of this source code is governed by a BSD-style
+// license that can be found in the LICENSE file.
+
+#include "textflag.h"
+#include "funcdata.h"
+
+//
+// Additional system call support for AMD64, FreeBSD
+//
+
+// func rawVforkSyscall(trap int64, a1, a2, a3 int64) (r1, err int64)
+TEXT	·rawVforkSyscall(SB),NOSPLIT|NOFRAME,$0-48
+	MOVQ	a1+8(FP), DI
+	MOVQ	a2+16(FP), SI
+	MOVQ	a3+24(FP), DX
+	MOVQ	$0, R10
+	MOVQ	$0, R8
+	MOVQ	$0, R9
+	MOVQ	trap+0(FP), AX	// syscall entry
+	POPQ	R12		// preserve return address
+	SYSCALL
+	PUSHQ	R12
+	JCC	ok1
+	MOVQ	$-1, r1+32(FP)	// r1
+	MOVQ	AX, err+40(FP)	// errno
+	RET
+ok1:
+	MOVQ	AX, r1+32(FP)	// r1
+	MOVQ	$0, err+40(FP)	// errno
+	RET
