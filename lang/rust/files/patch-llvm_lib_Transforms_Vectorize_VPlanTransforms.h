# LLVM release/23.x commit 5b10d2d74929 ([LV] Have ExtractValue match the shape of the operand,
# https://github.com/llvm/llvm-project/pull/229927), part of LLVM 23.1.6; Rust 1.100.0 bundles 23.1.5.
# The loop vectorizer narrowed an extractvalue of a widened struct-returning
# intrinsic (e.g. llvm.sadd.with.overflow) to a single scalar, producing invalid IR
# ("Cannot select: i64 = sign_extend v4i32" in ISel). Hit on powerpc64le by every
# consumer of the libbz2-rs-sys crate (devel/py-maturin, security/proton-pass-cli).

--- src/llvm-project/llvm/lib/Transforms/Vectorize/VPlanTransforms.h.orig
+++ src/llvm-project/llvm/lib/Transforms/Vectorize/VPlanTransforms.h
@@ -455,7 +455,7 @@
   static void materializeBackedgeTakenCount(VPlan &Plan,
                                             VPBasicBlock *VectorPH);
 
-  /// Add explicit Build[Struct]Vector recipes to Pack multiple scalar values
+  /// Add explicit BuildVector recipes to Pack multiple scalar values
   /// into vectors and Unpack recipes to extract scalars from vectors as
   /// needed.
   static void materializePacksAndUnpacks(VPlan &Plan);
