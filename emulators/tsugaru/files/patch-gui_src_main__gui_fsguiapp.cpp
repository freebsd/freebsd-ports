--- gui/src/main_gui/fsguiapp.cpp.orig	2026-05-22 23:47:55 UTC
+++ gui/src/main_gui/fsguiapp.cpp
@@ -311,7 +311,7 @@ void FsGuiMainCanvas::Initialize(int argc,char *argv[]
 		getcwd(cwd,1024);
 
 		FsChangeToProgramDir();
-		if(true==ui.Load(langFile))
+		if(true==ui.Load(langFile) || true==ui.Load("%%DATADIR%%/"+langFile))
 		{
 			std::cout << "Loaded "+langFile << "\n";
 		}
