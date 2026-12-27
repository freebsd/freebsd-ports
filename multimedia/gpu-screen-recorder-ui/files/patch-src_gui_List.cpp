--- src/gui/List.cpp.orig	2026-12-22 20:24:14 UTC
+++ src/gui/List.cpp
@@ -1,7 +1,7 @@
 #include "../../include/gui/List.hpp"
 #include "../../include/Theme.hpp"
 
-static float floor(float f) {
+static float gui_floor(float f) {
     return (int)f;
 }
 
@@ -70,9 +70,9 @@ namespace gsr {
                     // and other widgets.
                     // Also take this widget alignment into consideration in get_size.
                     if(widget->get_horizontal_alignment() == Widget::Alignment::CENTER && parent_inner_size.x > 0.001f)
-                        offset.x = floor(parent_inner_size.x * 0.5f - widget_size.x * 0.5f);
+                        offset.x = gui_floor(parent_inner_size.x * 0.5f - widget_size.x * 0.5f);
                     else if(content_alignment == Alignment::CENTER)
-                        offset.x = floor(size.x * 0.5f - widget_size.x * 0.5f);
+                        offset.x = gui_floor(size.x * 0.5f - widget_size.x * 0.5f);
                     else
                         offset.x = 0.0f;
 
@@ -134,7 +134,7 @@ namespace gsr {
     }
 
     float List::get_spacing() const {
-        return floor(spacing_scale * get_theme().scale_height);
+        return gui_floor(spacing_scale * get_theme().scale_height);
     }
 
     void List::set_row_spacing(float spacing) {
@@ -192,7 +192,7 @@ namespace gsr {
                     first_widget_in_row = false;
 
                     const mgl::vec2f widget_size = widget->get_size();
-                    const float y = content_alignment == Alignment::CENTER ? floor(row_height * 0.5f - widget_size.y * 0.5f) : 0.0f;
+                    const float y = content_alignment == Alignment::CENTER ? gui_floor(row_height * 0.5f - widget_size.y * 0.5f) : 0.0f;
                     place_widget(*widget, mgl::vec2f(x, row_y + y));
                     x += widget_size.x;
                 }
