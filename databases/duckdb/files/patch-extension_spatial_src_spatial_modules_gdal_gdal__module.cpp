--- extension/spatial/src/spatial/modules/gdal/gdal_module.cpp.orig
+++ extension/spatial/src/spatial/modules/gdal/gdal_module.cpp
@@ -2309,7 +2309,7 @@
 	static std::once_flag loaded;
 	std::call_once(loaded, [&]() {
 		// Register all embedded drivers (dont go looking for plugins)
-		OGRRegisterAllInternal();
+		OGRRegisterAll();
 
 		// GDAL error handler. For ordinary failures we MUST NOT throw from here: GDAL is not exception-safe and an
 		// exception thrown from the handler unwinds through GDAL's own frames, leaking memory and potentially
