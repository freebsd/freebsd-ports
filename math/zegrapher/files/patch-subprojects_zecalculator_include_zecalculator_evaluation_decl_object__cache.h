-- Replace std::flat_map with std::map because FreeBSD 15.1's libc++ does not
-- yet implement std::flat_map, which breaks the configure check on that
-- platform.

--- subprojects/zecalculator/include/zecalculator/evaluation/decl/object_cache.h.orig	2026-12-21 08:44:52 UTC
+++ subprojects/zecalculator/include/zecalculator/evaluation/decl/object_cache.h
@@ -26,7 +26,7 @@
 #include <ranges>
 #include <type_traits>
 #include <utility>
-#include <flat_map>
+#include <map>
 
 namespace zc {
 namespace eval {
@@ -74,7 +74,7 @@ struct ObjectCache {
   /// @returns the cached value, if it exists
   std::optional<double> get_value(size_t object_revision, double key);
 
-  const std::flat_map<double, double>& get_cache() const { return cache; }
+  const std::map<double, double>& get_cache() const { return cache; }
 
 protected:
   /// @note added 'std::monostate' argument just so we use it as a delegate constructor for both
@@ -86,7 +86,7 @@ struct ObjectCache {
 
   void pop_oldest();
 
-  std::flat_map<double, double> cache;
+  std::map<double, double> cache;
 
   /// @brief indices of cache, sorted from oldest to newest
   std::deque<size_t> age_sorted_indices;
