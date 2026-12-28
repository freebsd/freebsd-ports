--- src/element/columnLayout/ColumnLayout.cpp.orig	2026-12-26 14:55:13 UTC
+++ src/element/columnLayout/ColumnLayout.cpp
@@ -86,7 +86,7 @@ std::optional<Hyprutils::Math::Vector2D> CColumnLayout
     Vector2D max;
     for (const auto& child : CHILDREN) {
         // We never want percent children to drive the preferred size of their parent.
-        Vector2D childPref = child->preferredSize(parentForChild, false).value_or({ 0, 0 });
+        Vector2D childPref = child->preferredSize(parentForChild, false).value_or(Vector2D{ 0, 0 });
 
         max.x = std::max(max.x, childPref.x);
         max.y += childPref.y + m_impl->data.gap;
