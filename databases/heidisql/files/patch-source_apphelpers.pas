--- source/apphelpers.pas.orig	2026-12-11 05:52:51 UTC
+++ source/apphelpers.pas
@@ -3296,7 +3296,11 @@ begin
   // instance check nor block restoring query tabs.
   Result := False;
   OwnUid := Cardinal(FpGetuid);
+{$IFDEF FREEBSD}
+  if RunCommand('ps', ['-axo', 'uid,pid,comm'], Buffer) then begin
+{$ELSE}
   if RunCommand('ps', ['-axo', 'uid=,pid=,comm='], Buffer) then begin
+{$ENDIF}
     for Line in Buffer.Split([#10, #13], TStringSplitOptions.ExcludeEmpty) do begin
       Rest := Line;
       // An unparsable uid becomes High(Cardinal), which is never our own uid
