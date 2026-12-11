--- source/preferences.pas.orig	2026-12-05 11:56:47 UTC
+++ source/preferences.pas
@@ -15,7 +15,11 @@ uses
   SynEdit, laz.VirtualTrees, SynEditKeyCmds, ActnList, Menus,
   dbstructures, RegExpr, EditBtn, LCLType, StrUtils, SpinEx,
   extra_controls, reformatter, Buttons, ColorBox, LCLProc, LCLIntf, lazaruscompat, FileUtil,
-  vktable, generic_types;
+  vktable, generic_types
+{$IFDEF CPUAARCH64 AND $IFDEF FREEBSD}
+  , LazEditTextAttributes
+{$ENDIF}
+  ;
 
 type
   TShortcutItemData = record
@@ -604,7 +608,11 @@ begin
     ')';
   SynSQLSynSQLSample.TableNames.CommaText := 'tableA,tableB';
   for i:=0 to SynSQLSynSQLSample.AttrCount - 1 do begin
+{$IFDEF CPUAARCH64 AND $IFDEF FREEBSD}
+    SynSQLSynSQLSample.Attribute[i].Assign(FAppColorScheme.SynSqlSyn.Attribute[i]);
+{$ELSE}
     SynSQLSynSQLSample.Attribute[i].AssignColorAndStyle(FAppColorScheme.SynSqlSyn.Attribute[i]);
+{$ENDIF}
     comboSQLColElement.Items.Add(SynSQLSynSQLSample.Attribute[i].Name);
   end;
   comboSQLColElement.Items.Add(_('Active line background'));
@@ -814,7 +822,11 @@ var
 procedure TfrmPreferences.SQLFontChange(Sender: TObject);
 var
   AttriIdx: Integer;
+{$IFDEF CPUAARCH64 AND $IFDEF FREEBSD}
+  Attri: TLazEditTextAttribute;
+{$ELSE}
   Attri: TSynHighlighterAttributes;
+{$ENDIF}
   Foreground, Background: TColor;
   FontStyle: Integer;
 begin
@@ -960,8 +972,13 @@ begin
   // Color preset selected
   ColorScheme := AppColorSchemes[comboEditorColorsPreset.ItemIndex];
   for j:=0 to SynSQLSynSQLSample.AttrCount - 1 do begin
+{$IFDEF CPUAARCH64 AND $IFDEF FREEBSD}
+    SynSQLSynSQLSample.Attribute[j].Assign(ColorScheme.SynSqlSyn.Attribute[j]);
+    FAppColorScheme.SynSqlSyn.Attribute[j].Assign(ColorScheme.SynSqlSyn.Attribute[j]);
+{$ELSE}
     SynSQLSynSQLSample.Attribute[j].AssignColorAndStyle(ColorScheme.SynSqlSyn.Attribute[j]);
     FAppColorScheme.SynSqlSyn.Attribute[j].AssignColorAndStyle(ColorScheme.SynSqlSyn.Attribute[j]);
+{$ENDIF}
   end;
   SynMemoSQLSample.LineHighlightColor.Background := ColorScheme.ActiveLineBackground;
   SynMemoSQLSample.BracketMatchColor.Foreground := ColorScheme.MatchingBraceForeground;
@@ -1024,7 +1041,11 @@ var
 procedure TfrmPreferences.comboSQLColElementChange(Sender: TObject);
 var
   AttriIdx: Integer;
+{$IFDEF CPUAARCH64 AND $IFDEF FREEBSD}
+  Attri: TLazEditTextAttribute;
+{$ELSE}
   Attri: TSynHighlighterAttributes;
+{$ENDIF}
   Foreground, Background: TColor;
 begin
   AttriIdx := comboSQLColElement.ItemIndex;
@@ -1069,7 +1090,11 @@ var
 procedure TfrmPreferences.SynMemoSQLSampleClick(Sender: TObject);
 var
   Token: String;
+{$IFDEF CPUAARCH64 AND $IFDEF FREEBSD}
+  Attri: TLazEditTextAttribute;
+{$ELSE}
   Attri: TSynHighlighterAttributes;
+{$ENDIF}
   AttriIdx: Integer;
   sm: TSynEdit;
 begin
