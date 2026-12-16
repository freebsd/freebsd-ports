--- ui/accessibility/ax_tree_unittest.cc.orig	2026-12-05 04:58:40 UTC
+++ ui/accessibility/ax_tree_unittest.cc
@@ -9,9 +9,9 @@
 #include "base/strings/string_number_conversions.h"
 #include "base/strings/stringprintf.h"
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include <atk/atk.h>
-#endif  // BUILDFLAG(IS_LINUX)
+#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 
 #include "base/scoped_observation.h"
 #include "base/strings/to_string.h"
@@ -5173,7 +5173,7 @@ TEST(AXTreeTest, UnserializeErrors) {
 #endif
 }
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 TEST(AXTreeTest, CreateAndClearLinuxExtraAnnouncementNodes) {
   AXNodeData root;
   root.id = 1;
@@ -5512,7 +5512,7 @@ TEST(AXTreeTest, ExtraAnnouncementNodesClearedDuringRo
   ASSERT_NE(nullptr, third_assertive);
   EXPECT_EQ(tree.root(), third_assertive->GetUnignoredParent());
 }
-#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 
 #if AX_FAIL_FAST_BUILD()
 TEST(AXTreeTest, ReparentToNewRoot) {
