-- Replace std::flat_map-specific .keys()/.values() test helpers with helpers
-- that work on std::map, since the ObjectCache implementation was switched to
-- std::map for FreeBSD 15.1 compatibility.

--- subprojects/zecalculator/test/utils.cpp.orig	2026-12-21 08:44:52 UTC
+++ subprojects/zecalculator/test/utils.cpp
@@ -8,6 +8,24 @@ using namespace zc;
 
 using namespace zc;
 
+auto cache_keys = [](const auto& cache)
+{
+  std::vector<double> keys;
+  keys.reserve(cache.size());
+  for (const auto& [k, v] : cache)
+    keys.push_back(k);
+  return keys;
+};
+
+auto cache_values = [](const auto& cache)
+{
+  std::vector<double> values;
+  values.reserve(cache.size());
+  for (const auto& [k, v] : cache)
+    values.push_back(v);
+  return values;
+};
+
 int main()
 {
   using namespace boost::ut;
@@ -36,29 +54,29 @@ int main()
     cache.insert(0, 4., 9.);
     cache.insert(0, 0., 10.);
 
-    std::vector vals = cache.get_cache().values();
+    std::vector vals = cache_values(cache.get_cache());
     std::ranges::sort(vals);
 
-    expect(vals == std::vector{7., 8., 9., 10.}) << cache.get_cache().values();
-    expect(cache.get_cache().keys() == std::vector{0., 0.5, 3., 4.}) << cache.get_cache().keys();
+    expect(vals == std::vector{7., 8., 9., 10.}) << cache_values(cache.get_cache());
+    expect(cache_keys(cache.get_cache()) == std::vector{0., 0.5, 3., 4.}) << cache_keys(cache.get_cache());
 
     cache.set_buffer_size(6);
     cache.insert(0, -1., 11.);
     cache.insert(0, 3.5, 12.);
 
-    vals = cache.get_cache().values();
+    vals = cache_values(cache.get_cache());
     std::ranges::sort(vals);
 
-    expect(vals == std::vector{7., 8., 9., 10., 11., 12.}) << cache.get_cache().values();
-    expect(cache.get_cache().keys() == std::vector{-1., 0., 0.5, 3., 3.5, 4.}) << cache.get_cache().keys();
+    expect(vals == std::vector{7., 8., 9., 10., 11., 12.}) << cache_values(cache.get_cache());
+    expect(cache_keys(cache.get_cache()) == std::vector{-1., 0., 0.5, 3., 3.5, 4.}) << cache_keys(cache.get_cache());
 
     cache.set_buffer_size(3);
 
-    vals = cache.get_cache().values();
+    vals = cache_values(cache.get_cache());
     std::ranges::sort(vals);
 
-    expect(vals == std::vector{10., 11., 12.}) << cache.get_cache().values();
-    expect(cache.get_cache().keys() == std::vector{-1., 0., 3.5}) << cache.get_cache().keys();
+    expect(vals == std::vector{10., 11., 12.}) << cache_values(cache.get_cache());
+    expect(cache_keys(cache.get_cache()) == std::vector{-1., 0., 3.5}) << cache_keys(cache.get_cache());
   };
 
   "ObjectCache: update existing key in full cache preserves siblings"_test = []()
@@ -69,20 +87,20 @@ int main()
     // and the age, but must NOT evict any other entry
     cache.insert(0, 2., 20.);
 
-    expect(cache.get_cache().keys() == std::vector{1., 2., 3., 4.})
-      << cache.get_cache().keys();
-    expect(cache.get_cache().values() == std::vector{1., 20., 3., 4.})
-      << cache.get_cache().values();
+    expect(cache_keys(cache.get_cache()) == std::vector{1., 2., 3., 4.})
+      << cache_keys(cache.get_cache());
+    expect(cache_values(cache.get_cache()) == std::vector{1., 20., 3., 4.})
+      << cache_values(cache.get_cache());
 
     // 1 is the oldest now; the next *new* key should evict it
     cache.insert(0, 5., 50.);
-    expect(cache.get_cache().keys() == std::vector{2., 3., 4., 5.})
-      << cache.get_cache().keys();
+    expect(cache_keys(cache.get_cache()) == std::vector{2., 3., 4., 5.})
+      << cache_keys(cache.get_cache());
 
     // and re-inserting 2 (which was just refreshed) again should leave size==4
     cache.insert(0, 2., 200.);
-    expect(cache.get_cache().keys() == std::vector{2., 3., 4., 5.})
-      << cache.get_cache().keys();
+    expect(cache_keys(cache.get_cache()) == std::vector{2., 3., 4., 5.})
+      << cache_keys(cache.get_cache());
     expect(cache.get_value(0, 2.) == std::optional{200.});
   };
 
@@ -95,7 +113,7 @@ int main()
 
     cache.insert(1, 5., 50.);
 
-    expect(cache.get_cache().keys() == std::vector{5.}) << cache.get_cache().keys();
+    expect(cache_keys(cache.get_cache()) == std::vector{5.}) << cache_keys(cache.get_cache());
     expect(cache.get_value(1, 5.) == std::optional{50.});
     expect(not cache.get_value(0, 1.).has_value());
     expect(cache.get_cached_revision() == 1_u);
@@ -107,7 +125,7 @@ int main()
 
     cache.set_buffer_size(0);
 
-    expect(cache.get_cache().keys().empty()) << cache.get_cache().keys();
+    expect(cache_keys(cache.get_cache()).empty()) << cache_keys(cache.get_cache());
     expect(cache.get_buffer_size() == 0_u);
   };
 
@@ -118,14 +136,14 @@ int main()
     cache.insert(0, 2., 20.);
     cache.insert(0, 3., 30.);
 
-    expect(cache.get_cache().keys() == std::vector{3.}) << cache.get_cache().keys();
-    expect(cache.get_cache().values() == std::vector{30.}) << cache.get_cache().values();
+    expect(cache_keys(cache.get_cache()) == std::vector{3.}) << cache_keys(cache.get_cache());
+    expect(cache_values(cache.get_cache()) == std::vector{30.}) << cache_values(cache.get_cache());
 
     // re-inserting the same key in a size-1 cache should be a value update,
     // not a clear-and-reinsert
     cache.insert(0, 3., 300.);
-    expect(cache.get_cache().keys() == std::vector{3.}) << cache.get_cache().keys();
-    expect(cache.get_cache().values() == std::vector{300.}) << cache.get_cache().values();
+    expect(cache_keys(cache.get_cache()) == std::vector{3.}) << cache_keys(cache.get_cache());
+    expect(cache_values(cache.get_cache()) == std::vector{300.}) << cache_values(cache.get_cache());
   };
 
   "ObjectCache: shrink to a non-empty size keeps the newest entries"_test = []()
@@ -139,8 +157,8 @@ int main()
     cache.set_buffer_size(2);
 
     // only the two newest entries (3 and 4) should remain
-    expect(cache.get_cache().keys() == std::vector{3., 4.}) << cache.get_cache().keys();
-    expect(cache.get_cache().values() == std::vector{3., 4.}) << cache.get_cache().values();
+    expect(cache_keys(cache.get_cache()) == std::vector{3., 4.}) << cache_keys(cache.get_cache());
+    expect(cache_values(cache.get_cache()) == std::vector{3., 4.}) << cache_values(cache.get_cache());
     expect(cache.get_buffer_size() == 2_u);
   };
 
