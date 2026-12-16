--- src/element/columnLayout/ColumnLayout.cpp.orig	2026-12-06 17:49:00 UTC
+++ src/element/columnLayout/ColumnLayout.cpp
@@ -79,7 +79,7 @@ std::optional<Hyprutils::Math::Vector2D> CColumnLayout
     Vector2D   max;
     for (const auto& child : CHILDREN) {
         // We never want percent children to drive the preferred size of their parent.
-        Vector2D childPref = child->preferredSize(parentForChild, false).value_or({ 0, 0 });
+        Vector2D childPref = child->preferredSize(parentForChild, false).value_or(Vector2D{ 0, 0 });
 
         max.x = std::max(max.x, childPref.x);
         max.y += childPref.y + m_impl->data.gap;
