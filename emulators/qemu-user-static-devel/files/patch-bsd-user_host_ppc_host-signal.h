--- bsd-user/host/ppc/host-signal.h.orig	2022-02-04 18:27:07 UTC
+++ bsd-user/host/ppc/host-signal.h
@@ -14,12 +14,12 @@ static inline uintptr_t host_signal_pc(ucontext_t *uc)
 
 static inline uintptr_t host_signal_pc(ucontext_t *uc)
 {
-    return uc->uc_mcontext.mc_ssr0;
+    return uc->uc_mcontext.mc_srr0;
 }
 
 static inline void host_signal_set_pc(ucontext_t *uc, uintptr_t pc)
 {
-    uc->uc_mcontext.mc_ssr0 = pc;
+    uc->uc_mcontext.mc_srr0 = pc;
 }
 
 static inline bool host_signal_write(siginfo_t *info, ucontext_t *uc)
