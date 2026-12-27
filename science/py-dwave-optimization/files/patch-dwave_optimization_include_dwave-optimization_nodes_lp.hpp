-- Add missing out-of-line destructor declarations for the LP node classes so
-- their type_info objects are emitted as strong (GLOBAL) symbols in
-- libdwave-optimization.so.  Without this, the Cython lp.so module emits its
-- own copies of the polymorphic base LinearProgramNodeBase type, which
-- breaks cross-DSO dynamic_cast from LinearProgramNode to LinearProgramNodeBase
-- on FreeBSD/Clang.
--- dwave/optimization/include/dwave-optimization/nodes/lp.hpp.orig	2026-12-15 13:30:23 UTC
+++ dwave/optimization/include/dwave-optimization/nodes/lp.hpp
@@ -34,6 +34,9 @@
 /// A logical node that propagates whether or not its predecessor LinearProgram is feasible.
 class LinearProgramFeasibleNode : public ScalarOutputMixin<EqualityMixin<ArrayNode>, true> {
  public:
+
+    virtual ~LinearProgramFeasibleNode();
+
     explicit LinearProgramFeasibleNode(LinearProgramNodeBase* lp_ptr);
 
     /// @copydoc Node::initialize_state()
@@ -60,6 +63,8 @@
 
 class LinearProgramNodeBase : public Node {
  public:
+    virtual ~LinearProgramNodeBase();
+
     /// Feasibility tolerance
     static constexpr double feasibility_tolerance() { return 1e-07; }
 
@@ -121,6 +126,9 @@
 ///         callback=None, options=None, x0=None, integrality=None)
 class LinearProgramNode : public EqualityMixin<LinearProgramNodeBase, LinearProgramNode> {
  public:
+
+    virtual ~LinearProgramNode();
+
     using linprog_type = std::function<std::vector<double>(
         std::span<const double> c,
         std::span<const double> b_lb,
@@ -228,6 +236,9 @@
 /// LinearProgramNode. Note that the output is undefined if the solution is not feasible.
 class LinearProgramObjectiveValueNode : public ScalarOutputMixin<EqualityMixin<ArrayNode>, true> {
  public:
+
+    virtual ~LinearProgramObjectiveValueNode();
+
     explicit LinearProgramObjectiveValueNode(LinearProgramNodeBase* lp_ptr);
 
     /// @copydoc Node::initialize_state()
@@ -256,6 +267,9 @@
 /// solution may not be feasible or optimial.
 class LinearProgramSolutionNode : public ArrayOutputMixin<EqualityMixin<ArrayNode>> {
  public:
+
+    virtual ~LinearProgramSolutionNode();
+
     explicit LinearProgramSolutionNode(LinearProgramNodeBase* lp_ptr);
 
     /// @copydoc Array::buff()
