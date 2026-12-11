--- source/about.pas.orig	2026-12-05 11:56:47 UTC
+++ source/about.pas
@@ -120,7 +120,7 @@ begin
   Caption := f_('About %s', [APPNAME]);
   lblAppName.Caption := APPNAME;
   lblAppVersion.Caption := _('Version') + ' ' + AppVersion;
-  lblAppCompiled.Caption := f_('Compiled on: %s with', [DateTimeToStr(GetFileModTime(Application.ExeName))]);
+  lblAppCompiled.Caption := f_('Compiled on: %s with', [DateTimeToStr(GetFileModTime({$IFDEF FREEBSD}'/usr/local/bin/'+{$ENDIF}Application.ExeName))]);
   lnklblCompiler.Caption := GetCompilerVersion;
   lnklblCompiler.Hint := 'https://www.lazarus-ide.org/?utm_source='+APPNAME;
   lnklblWebpage.Caption := APPDOMAIN;
