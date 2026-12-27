Fix the aarch64 bootstrap link on systems whose C compiler links a
system compiler-rt that already defines the aarch64 FMV symbols.

The CMake bootstrap compiles a compiler_rt.c generated from
lib/compiler_rt.zig (via -ofmt=c) and links it with zig2.c using the host C
compiler.  In that mode compiler_rt.zig's symbol() helper exports with strong
linkage, so compiler_rt.c defines __aarch64_cpu_features and
__init_cpu_features_resolver.

zig2.c uses outline atomics, which reference __aarch64_have_lse_atomics; on
FreeBSD that pulls the system compiler-rt aarch64.o into the link, and it
defines the same two symbols, so the link fails with:

  ld.lld: error: duplicate symbol: __init_cpu_features_resolver
  ld.lld: error: duplicate symbol: __aarch64_cpu_features

The FMV stubs are only needed for the final compiler-rt object, not for the
C-backend bootstrap, and the system compiler-rt provides them there.  Skip
them when compiling to C.

Upstream: https://codeberg.org/ziglang/zig/issues/37004 (same bootstrap
duplicate-symbol class, fixed after 0.17.0).

--- lib/compiler_rt/fmv.zig.orig
+++ lib/compiler_rt/fmv.zig
@@ -9,7 +9,12 @@
     // uses function multiversioning will link correctly, albeit with the
     // slowest variant of a function.
 
-    if (builtin.target.cpu.arch.isAarch64()) _ = aarch64;
+    // When compiling to C (the CMake bootstrap), skip the aarch64 stubs: the
+    // generated compiler_rt.c is linked with the host C compiler, whose system
+    // compiler-rt already provides these symbols (it is pulled in for the
+    // outline-atomic __aarch64_have_lse_atomics used by zig2.c), and the strong
+    // linkage below would otherwise collide with it as a duplicate symbol.
+    if (builtin.target.cpu.arch.isAarch64() and builtin.object_format != .c) _ = aarch64;
     if (builtin.target.cpu.arch.isLoongarch()) _ = loongarch;
     if (builtin.target.cpu.arch.isRiscv()) _ = riscv;
     if (builtin.target.cpu.arch.isX86()) _ = x86;
