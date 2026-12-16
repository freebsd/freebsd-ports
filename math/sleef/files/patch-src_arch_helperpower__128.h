--- src/arch/helperpower_128.h.orig	2025-03-26 16:19:18 UTC
+++ src/arch/helperpower_128.h
@@ -334,20 +334,34 @@ static INLINE vopmask vcast_vo32_vo64(vopmask m)
 static INLINE vopmask vcast_vo32_vo64(vopmask m)
 { return (vopmask)vec_pack((v__u64)m, (v__u64)m); }
 // clip 64-bit lanes to lower 32-bit
+#if defined(__BIG_ENDIAN__) && !defined(_AIX)
 static INLINE vint vcastu_vi_vi2(vint2 vi2)
+{ return vec_mergee(vi2, vec_splat(vi2, 2)); }
+static INLINE vint vcastu_vi_vm(vmask vi2)
+{ return vec_mergee((vint2)vi2, vec_splat((vint2)vi2, 2)); }
+#else
+static INLINE vint vcastu_vi_vi2(vint2 vi2)
 { return vec_mergeo(vi2, vec_splat(vi2, 3)); }
 static INLINE vint vcastu_vi_vm(vmask vi2)
 { return vec_mergeo((vint2)vi2, vec_splat((vint2)vi2, 3)); }
+#endif
 
 
 // expand lower 32-bit mask
 static INLINE vopmask vcast_vo64_vo32(vopmask m)
 { return vec_mergeh(m, m); }
 // unsigned expand lower 32-bit integer
+#if defined(__BIG_ENDIAN__) && !defined(_AIX)
 static INLINE vint2 vcastu_vi2_vi(vint vi)
+{ return vec_mergeh(vi, vzero__vi()); }
+static INLINE vmask vcastu_vm_vi(vint vi)
+{ return (vmask)vec_mergeh(vi, vzero__vi()); }
+#else
+static INLINE vint2 vcastu_vi2_vi(vint vi)
 { return vec_mergeh(vzero__vi(), vi); }
 static INLINE vmask vcastu_vm_vi(vint vi)
 { return (vmask)vec_mergeh(vzero__vi(), vi); }
+#endif
 
 static INLINE vopmask vcast_vo_i(int i) {
   i = i ? -1 : 0;
@@ -380,8 +394,13 @@ static INLINE vdouble vcast_vd_vi(vint vi)
 }
 
 // zip two scalars
+#if defined(__BIG_ENDIAN__) && !defined(_AIX)
 static INLINE vmask vcast_vm_i_i(int l, int h)
+{ return (vmask)vec_mergeh(vsetall__vi2(l), vsetall__vi2(h)); }
+#else
+static INLINE vmask vcast_vm_i_i(int l, int h)
 { return (vmask)vec_mergeh(vsetall__vi2(h), vsetall__vi2(l)); }
+#endif
 
 static INLINE vmask vcast_vm_i64(int64_t i) {
   return (vmask)vsetall__s64(i);
@@ -411,7 +430,11 @@ static INLINE vint vtruncate_vi_vd(vdouble vd)
 #else
   __asm__ __volatile__("xvcvdpsxws %x0,%x1" : "=wa" (ret) : "wa" (vd));
 #endif
+#if defined(__BIG_ENDIAN__) && !defined(_AIX)
+  return vec_mergee(ret, vec_splat(ret, 2));
+#else
   return vec_mergeo(ret, vec_splat(ret, 3));
+#endif
 }
 
 static INLINE vdouble vtruncate_vd_vd(vdouble vd)
@@ -860,7 +883,11 @@ static INLINE vint vcast_vi_vm(vmask vm) {
 #define vsrl64_vm_vm_i(x, c) ((vmask)vec_sr((__vector signed long long)x, (__vector unsigned long long)vsetall__vm(c)))
 
 static INLINE vint vcast_vi_vm(vmask vm) {
+#if defined(__BIG_ENDIAN__) && !defined(_AIX)
+  return (vint) { (int)vm[1], (int)vm[3] };
+#else
   return (vint) { (int)vm[0], (int)vm[2] };
+#endif
 }
 
 static INLINE vmask vcast_vm_vi(vint vi) {
