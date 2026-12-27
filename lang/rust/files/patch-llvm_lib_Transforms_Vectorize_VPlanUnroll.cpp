# LLVM release/23.x commit 5b10d2d74929 ([LV] Have ExtractValue match the shape of the operand,
# https://github.com/llvm/llvm-project/pull/229927), part of LLVM 23.1.6; Rust 1.100.0 bundles 23.1.5.
# The loop vectorizer narrowed an extractvalue of a widened struct-returning
# intrinsic (e.g. llvm.sadd.with.overflow) to a single scalar, producing invalid IR
# ("Cannot select: i64 = sign_extend v4i32" in ISel). Hit on powerpc64le by every
# consumer of the libbz2-rs-sys crate (devel/py-maturin, security/proton-pass-cli).

--- src/llvm-project/llvm/lib/Transforms/Vectorize/VPlanUnroll.cpp.orig
+++ src/llvm-project/llvm/lib/Transforms/Vectorize/VPlanUnroll.cpp
@@ -767,8 +767,7 @@
         assert(vputils::onlyFirstLaneUsed(OldPhi) &&
                "VPPhis expected to have only first lane used");
         auto *BVUser = dyn_cast_or_null<VPInstruction>(OldPhi->getSingleUser());
-        if (BVUser && match(BVUser, m_CombineOr(m_BuildVector(),
-                                                m_BuildStructVector()))) {
+        if (BVUser && match(BVUser, m_BuildVector())) {
           assert(BVUser->getOperand(0) == OldPhi &&
                  "Unexpected first operand of build vector user");
           BVUser->setOperand(Lane, NewPhi);
@@ -809,12 +808,12 @@
     return;
   }
 
-  // Create a BuildVector or BuildStructVector in successor block for every
-  // VPPhi in (first lane's) exiting block having vector uses. All their
+  // Create a BuildVector in successor block for every VPPhi in (first lane's)
+  // exiting block having vector uses. All their
   // operands are initialized to poison and will be replaced when processing
   // each clone, except for the operand of the first lane which set here.
   // BuildVectors are recorded to be replaced later by chains of insert-element
-  // and widen phi's.
+  // and widen phis.
   unsigned NumLanes = VF.getFixedValue();
   SmallVector<VPInstruction *> BuildVectors;
   for (auto &R : FirstLaneExiting->phis()) {
@@ -823,14 +822,10 @@
       continue;
 
     Type *ScalarTy = Phi->getScalarType();
-    bool IsStruct = isa<StructType>(ScalarTy);
     VPValue *Poison = Plan.getPoison(ScalarTy);
     SmallVector<VPValue *> BVOps(NumLanes, Poison);
-    auto *BV = new VPInstruction(IsStruct ? VPInstruction::BuildStructVector
-                                          : VPInstruction::BuildVector,
-                                 BVOps);
-    if (!IsStruct)
-      BuildVectors.push_back(BV);
+    auto *BV = new VPInstruction(VPInstruction::BuildVector, BVOps);
+    BuildVectors.push_back(BV);
     Phi->replaceAllUsesWith(BV);
     BV->setOperand(0, Phi);
     BV->insertBefore(*Successor, Successor->getFirstNonPhi());
@@ -973,12 +968,11 @@
       // operand, to have all LaneDefs as its operands.
       for (VPUser *U : to_vector(DefR->users())) {
         auto *VPI = dyn_cast<VPInstruction>(U);
-        if (!VPI || (VPI->getOpcode() != VPInstruction::BuildVector &&
-                     VPI->getOpcode() != VPInstruction::BuildStructVector))
+        if (!VPI || VPI->getOpcode() != VPInstruction::BuildVector)
           continue;
         assert(VPI->getNumOperands() == 1 &&
-               "Build(Struct)Vector must have a single operand before "
-               "replicating by VF");
+               "BuildVector must have a single operand before replicating by "
+               "VF");
         VPI->setOperand(0, LaneDefs[0]);
         for (VPValue *LaneDef : drop_begin(LaneDefs))
           VPI->addOperand(LaneDef);
