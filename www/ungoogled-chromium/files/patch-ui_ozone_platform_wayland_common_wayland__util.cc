--- ui/ozone/platform/wayland/common/wayland_util.cc.orig	2026-12-02 00:03:02 UTC
+++ ui/ozone/platform/wayland/common/wayland_util.cc
@@ -418,6 +418,7 @@ void RecordConnectionMetrics(wl_display* display) {
         {"weston", WaylandCompositor::kWeston},
     };
 
+#if !BUILDFLAG(IS_BSD)
     const int fd = wl_display_get_fd(display);
     if (fd == -1) {
       return WaylandCompositor::kUnknown;
@@ -443,6 +444,7 @@ void RecordConnectionMetrics(wl_display* display) {
         return compositor;
       }
     }
+#endif
 
     return WaylandCompositor::kOther;
   };
