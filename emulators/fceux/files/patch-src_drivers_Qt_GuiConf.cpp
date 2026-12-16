--- src/drivers/Qt/GuiConf.cpp.orig	2026-12-12 15:59:40 UTC
+++ src/drivers/Qt/GuiConf.cpp
@@ -535,7 +535,7 @@ void GuiConfDialog_t::openQss(void)
 #ifdef WIN32
 
 #else
-	d.setPath("/usr/share/fceux/qss");
+	d.setPath("%%PREFIX%%/share/fceux/qss");
 
 	if (d.exists())
 	{
@@ -639,7 +639,7 @@ void GuiConfDialog_t::openQPal(void)
 #ifdef WIN32
 
 #else
-	d.setPath("/usr/share/fceux/qss");
+	d.setPath("%%PREFIX%%/share/fceux/qss");
 
 	if (d.exists())
 	{
@@ -1384,7 +1384,7 @@ void GuiPaletteEditDialog_t::paletteSaveAs(void)
 #ifdef WIN32
 
 #else
-	d.setPath("/usr/share/fceux/qss");
+	d.setPath("%%PREFIX%%/share/fceux/qss");
 
 	if (d.exists())
 	{
