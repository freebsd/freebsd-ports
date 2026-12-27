# LLVM release/23.x commit 5b10d2d74929 ([LV] Have ExtractValue match the shape of the operand,
# https://github.com/llvm/llvm-project/pull/229927), part of LLVM 23.1.6; Rust 1.100.0 bundles 23.1.5.
# The loop vectorizer narrowed an extractvalue of a widened struct-returning
# intrinsic (e.g. llvm.sadd.with.overflow) to a single scalar, producing invalid IR
# ("Cannot select: i64 = sign_extend v4i32" in ISel). Hit on powerpc64le by every
# consumer of the libbz2-rs-sys crate (devel/py-maturin, security/proton-pass-cli).

--- src/llvm-project/llvm/lib/Transforms/Vectorize/VPlanPatternMatch.h.orig
+++ src/llvm-project/llvm/lib/Transforms/Vectorize/VPlanPatternMatch.h
@@ -344,13 +344,6 @@
   return m_VPInstruction<VPInstruction::BuildVector>();
 }
 
-/// BuildStructVector matches only its opcode, w/o matching its operands as the
-/// number of operands is not fixed.
-inline VPInstruction_match<VPInstruction::BuildStructVector>
-m_BuildStructVector() {
-  return m_VPInstruction<VPInstruction::BuildStructVector>();
-}
-
 template <typename Op0_t>
 inline VPInstruction_match<Instruction::Freeze, Op0_t>
 m_Freeze(const Op0_t &Op0) {
