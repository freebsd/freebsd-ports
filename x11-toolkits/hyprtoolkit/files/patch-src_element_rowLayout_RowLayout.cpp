--- src/element/rowLayout/RowLayout.cpp.orig	2026-11-29 12:48:26 UTC
+++ src/element/rowLayout/RowLayout.cpp
@@ -76,7 +76,7 @@ std::optional<Hyprutils::Math::Vector2D> CRowLayoutEle
     Vector2D max;
     for (const auto& child : impl->children) {
         // We never want percent children to drive the preferred size of their parent.
-        Vector2D childPref = child->preferredSize(parentForChild, false).value_or({ 0, 0 });
+        Vector2D childPref = child->preferredSize(parentForChild, false).value_or(Vector2D{ 0, 0 });
         max.x += childPref.x + m_impl->data.gap;
         max.y = std::max(max.y, childPref.y);
     }
