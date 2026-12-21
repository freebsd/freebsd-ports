-- Adjust ObjectCache implementation for std::map: std::map lacks the
-- std::flat_map-specific extract()/replace() API, so use normal insert/erase
-- operations instead.

--- subprojects/zecalculator/include/zecalculator/evaluation/impl/object_cache.h.orig	2026-12-21 08:44:52 UTC
+++ subprojects/zecalculator/include/zecalculator/evaluation/impl/object_cache.h
@@ -48,11 +48,7 @@ inline void ObjectCache::set_buffer_size(size_t new_bu
 
   if (new_buffer_size > cache.size())
   {
-    auto [keys, values] = std::move(cache).extract();
-    // we allow ourselves to go +1 above buffer size in inserts, for a tad leaner code there
-    keys.reserve(new_buffer_size + 1);
-    values.reserve(new_buffer_size + 1);
-    cache.replace(std::move(keys), std::move(values));
+    // std::map grows automatically on insert; no reservation needed
   }
   else if (new_buffer_size < cache.size())
   {
@@ -162,11 +158,9 @@ inline void ObjectCache::pop_oldest()
   age_sorted_indices.pop_front();
   std::ranges::for_each(age_sorted_indices, [&](size_t& i){ if (i >= pop_index) i--; });
 
-  auto&& [keys, values] = std::move(cache).extract();
-  keys.erase(keys.begin() + pop_index);
-  values.erase(values.begin() + pop_index);
-
-  cache.replace(std::move(keys), std::move(values));
+  auto it = cache.begin();
+  std::advance(it, pop_index);
+  cache.erase(it);
 }
 
 }
