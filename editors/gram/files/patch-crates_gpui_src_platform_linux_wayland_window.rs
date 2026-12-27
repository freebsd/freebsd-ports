-- Convert the exclusive edge value to zwlr_layer_surface_v1::Anchor explicitly for API compatibility.
-- upstreamed: https://github.com/zed-industries/gpui/pull/408

--- crates/gpui/src/platform/linux/wayland/window.rs.orig	2026-12-01 21:44:36 UTC
+++ crates/gpui/src/platform/linux/wayland/window.rs
@@ -169,7 +169,7 @@ impl WaylandSurfaceState {
             }
 
             if let Some(exclusive_edge) = options.exclusive_edge {
-                layer_surface.set_exclusive_edge(exclusive_edge.into());
+                layer_surface.set_exclusive_edge(zwlr_layer_surface_v1::Anchor::from(exclusive_edge));
             }
 
             return Ok(WaylandSurfaceState::LayerShell(WaylandLayerSurfaceState {
