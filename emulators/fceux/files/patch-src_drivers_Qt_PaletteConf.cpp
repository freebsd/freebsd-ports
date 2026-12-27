--- src/drivers/Qt/PaletteConf.cpp.orig	2026-12-12 16:00:59 UTC
+++ src/drivers/Qt/PaletteConf.cpp
@@ -591,7 +591,7 @@ void PaletteConfDialog_t::openPaletteFile(void)
 	}
 	else
 	{
-		d.setPath(QString("/usr/local/share/fceux/palettes"));
+		d.setPath(QString("%%PREFIX%%/share/fceux/palettes"));
 	}
 	if (!d.exists())
 	{
