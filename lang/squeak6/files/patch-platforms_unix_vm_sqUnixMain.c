--- platforms/unix/vm/sqUnixMain.c.orig	2026-06-27 09:13:44 UTC
+++ platforms/unix/vm/sqUnixMain.c
@@ -1028,6 +1028,20 @@ printRegisterState(FILE *file,ucontext_t *uap)
 			regs->mc_edi, regs->mc_edi, regs->mc_ebp, regs->mc_esp,
 			regs->mc_eip);
 	return v(regs->mc_eip);
+#elif __FreeBSD__ && __amd64__
+	mcontext_t *regs = &uap->uc_mcontext;
+	fprintf(file,
+			"    rax %14p rbx %14p rcx %14p rdx %14p\n"
+			"    rdi %14p rsi %14p rbp %14p rsp %14p\n"
+			"    r8  %14p r9  %14p r10 %14p r11 %14p\n"
+			"    r12 %14p r13 %14p r14 %14p r15 %14p\n"
+			"    rip %14p\n",
+			v(regs->mc_rax),v(regs->mc_rbx),v(regs->mc_rcx),v(regs->mc_rdx),
+			v(regs->mc_rdi),v(regs->mc_rsi),v(regs->mc_rbp),v(regs->mc_rsp),
+			v(regs->mc_r8),v(regs->mc_r9),v(regs->mc_r10),v(regs->mc_r11),
+			v(regs->mc_r12),v(regs->mc_r13),v(regs->mc_r14),v(regs->mc_r15),
+			v(regs->mc_rip));
+	return v(regs->mc_rip);
 #elif __linux__ && __x86_64__
 	greg_t *regs = (greg_t *)&uap->uc_mcontext.gregs;
 	fprintf(file,
