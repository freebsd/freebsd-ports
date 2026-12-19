--- src/ast/seq/seq_eq_facet.h.orig
+++ src/ast/seq/seq_eq_facet.h
@@ -111,7 +111,7 @@
     // substitution; otherwise return false.
     template <typename Elem>
     inline bool subst_in_trailed(trail_stack& trail, vector<Elem>& vec, unsigned idx, expr_ref_vector Elem::* member, expr* var, expr_ref_vector const& repl) {
-        expr_ref_vector& ts = vec[idx].*member;
+        expr_ref_vector& ts = std::invoke(member, vec[idx]);
         bool present = false;
         for (expr* t : ts)
             if (t == var) { present = true; break; }
