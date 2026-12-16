--- ui/views/test/ui_controls_factory_desktop_aura_ozone.cc.orig	2026-12-02 00:03:02 UTC
+++ ui/views/test/ui_controls_factory_desktop_aura_ozone.cc
@@ -243,7 +243,7 @@ bool SendMouseClick(MouseButton type, gfx::NativeWindo
                          window_hint);
 }
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 // static
 void ForceUseScreenCoordinatesOnce() {
   g_ozone_ui_controls_test_helper->ForceUseScreenCoordinatesOnce();
