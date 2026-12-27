--- src/drivers/Qt/LuaControl.cpp.orig	2026-12-12 16:00:12 UTC
+++ src/drivers/Qt/LuaControl.cpp
@@ -245,7 +245,7 @@ void LuaControlDialog_t::openLuaScriptFile(void)
 		}
 	}
 #ifndef WIN32
-	d.setPath("/usr/share/fceux/luaScripts");
+	d.setPath("%%PREFIX%%/share/fceux/luaScripts");
 
 	if (d.exists())
 	{
@@ -315,7 +315,7 @@ void LuaControlDialog_t::openLuaScriptFile(void)
 #ifdef WIN32
 		last.assign(FCEUI_GetBaseDirectory());
 #else
-		last.assign("/usr/share/fceux/luaScripts");
+		last.assign("%%PREFIX%%/share/fceux/luaScripts");
 #endif
 	}
 
