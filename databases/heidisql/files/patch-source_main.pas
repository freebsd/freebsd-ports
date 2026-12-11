--- source/main.pas.orig	2026-12-05 11:56:47 UTC
+++ source/main.pas
@@ -17,9 +17,12 @@ uses
   searchreplace, ImgList, IniFiles, LazFileUtils, LazUTF8, tabletools,
   lazaruscompat, extfiledialog, process, SynEditMiscClasses, Contnrs, SynExportHTML,
   progress_dialog
-  {$IFDEF WINDOWS}, ComObj{$ENDIF};
+  {$IFDEF WINDOWS}, ComObj{$ENDIF}
+  {$IFDEF CPUAARCH64 AND $IFDEF FREEBSD}
+  , LazEditTextAttributes
+  {$ENDIF}
+  ;
 
-
 {$IFDEF WINDOWS}
 const
   // Taskbar COM GUIDs from shlobj.h (FPC's ShlObj does not define them)
@@ -7590,7 +7593,11 @@ var
   Editor: TSynEdit;
   Token: String;
   CaretStart, CaretTokenTypeInt: Integer;
-  Attri: TSynHighlighterAttributes;
+{$IFDEF CPUAARCH64 AND $IFDEF FREEBSD}
+  Attri: TLazEditTextAttribute;
+{$ELSE}
+  Attri: TSynHighlighterAttributes;
+{$ENDIF}
   LineIdx, ColIdx, StartCol, EndCol: Integer;
   TableIndex: Integer;
   LineText, Word, Replacement: string;
@@ -7802,7 +7809,11 @@ var
 var
   Edit: TSynEdit;
   Token: String;
-  Attri: TSynHighlighterAttributes;
+{$IFDEF CPUAARCH64 AND $IFDEF FREEBSD}
+  Attri: TLazEditTextAttribute;
+{$ELSE}
+  Attri: TSynHighlighterAttributes;
+{$ENDIF}
   TokenType, TokenStart: Integer;
   RowColPos: TPoint;
   SQLFunc: TSQLFunction;
@@ -14013,7 +14024,11 @@ var
   Editors: TComponentList;
   BaseEditor: TSynEdit;
   KeyStroke: TSynEditKeyStroke;
-  Attri: TSynHighlighterAttributes;
+{$IFDEF CPUAARCH64 AND $IFDEF FREEBSD}
+  Attri: TLazEditTextAttribute;
+{$ELSE}
+  Attri: TSynHighlighterAttributes;
+{$ENDIF}
   Shortcut1, Shortcut2: TShortcut;
 begin
   // Setup all known TSynEdit's
