--- src/syscall/asm_freebsd_386.s.orig	2026-12-23 15:40:48 UTC
+++ src/syscall/asm_freebsd_386.s
@@ -0,0 +1,32 @@
+// Copyright 2026 The Go Authors. All rights reserved.
+// Use of this source code is governed by a BSD-style
+// license that can be found in the LICENSE file.
+
+#include "textflag.h"
+#include "funcdata.h"
+
+//
+// Additional system call support for 386, FreeBSD
+//
+
+// func rawVforkSyscall(trap, a1, a2, a3 uintptr) (r1, err uintptr)
+TEXT ·rawVforkSyscall(SB),NOSPLIT|NOFRAME,$0-24
+	MOVL	trap+0(FP), AX	// syscall entry
+	// slide args down on top of system call number
+	LEAL		a1+4(FP), SI
+	LEAL		trap+0(FP), DI
+	CLD
+	MOVSL
+	MOVSL
+	MOVSL
+	POPL	SI		// preserve return address
+	INT	$0x80
+	PUSHL	SI
+	JAE	ok1
+	MOVL	$-1, r1+16(FP)	// r1
+	MOVL	AX, err+20(FP)	// errno
+	RET
+ok1:
+	MOVL	AX, r1+16(FP)	// r1
+	MOVL	$0, err+20(FP)	// errno
+	RET
