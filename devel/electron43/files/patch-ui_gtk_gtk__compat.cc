--- ui/gtk/gtk_compat.cc.orig	2026-08-17 18:32:36 UTC
+++ ui/gtk/gtk_compat.cc
@@ -74,27 +74,47 @@ void* GetLibGio() {
 }
 
 void* GetLibGio() {
+#if BUILDFLAG(IS_BSD)
+  static void* libgio = DlOpen("libgio-2.0.so");
+#else
   static void* libgio = DlOpen("libgio-2.0.so.0");
+#endif
   return libgio;
 }
 
 void* GetLibGdkPixbuf() {
+#if BUILDFLAG(IS_BSD)
+  static void* libgdk_pixbuf = DlOpen("libgdk_pixbuf-2.0.so");
+#else
   static void* libgdk_pixbuf = DlOpen("libgdk_pixbuf-2.0.so.0");
+#endif
   return libgdk_pixbuf;
 }
 
 void* GetLibGdk3() {
+#if BUILDFLAG(IS_BSD)
+  static void* libgdk3 = DlOpen("libgdk-3.so");
+#else
   static void* libgdk3 = DlOpen("libgdk-3.so.0");
+#endif
   return libgdk3;
 }
 
 void* GetLibGtk3(bool check = true) {
+#if BUILDFLAG(IS_BSD)
+  static void* libgtk3 = DlOpen("libgtk-3.so", check);
+#else
   static void* libgtk3 = DlOpen("libgtk-3.so.0", check);
+#endif
   return libgtk3;
 }
 
 void* GetLibGtk4(bool check = true) {
+#if BUILDFLAG(IS_BSD)
+  static void* libgtk4 = DlOpen("libgtk-4.so", check);
+#else
   static void* libgtk4 = DlOpen("libgtk-4.so.1", check);
+#endif
   return libgtk4;
 }
 
@@ -135,10 +155,18 @@ bool LoadGtkImpl(ui::LinuxUiBackend backend) {
   // If GTK3 or GTK4 is somehow already loaded, then the preloaded library must
   // be used, because GTK3 and GTK4 have conflicting symbols and cannot be
   // loaded simultaneously.
+#if BUILDFLAG(IS_BSD)
+  if (dlopen("libgtk-3.so", RTLD_LAZY | RTLD_GLOBAL | RTLD_NOLOAD)) {
+#else
   if (dlopen("libgtk-3.so.0", RTLD_LAZY | RTLD_GLOBAL | RTLD_NOLOAD)) {
+#endif
     return LoadGtk3();
   }
+#if BUILDFLAG(IS_BSD)
+  if (dlopen("libgtk-4.so", RTLD_LAZY | RTLD_GLOBAL | RTLD_NOLOAD)) {
+#else
   if (dlopen("libgtk-4.so.1", RTLD_LAZY | RTLD_GLOBAL | RTLD_NOLOAD)) {
+#endif
     return LoadGtk4();
   }
 
