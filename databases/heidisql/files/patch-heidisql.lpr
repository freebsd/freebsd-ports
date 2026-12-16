--- heidisql.lpr.orig	2026-12-05 11:56:47 UTC
+++ heidisql.lpr
@@ -21,7 +21,7 @@ uses
 // authentication plugin can find it in the executable's export table.
 // FPC only allows exports in the main program, not in units, and not on macOS
 // (Mach-O does not support an exports section in the main executable).
-{$IFNDEF DARWIN}
+{$IF (not defined(DARWIN)) and (not defined(FREEBSD))}
 exports
   mysql_authentication_dialog_ask;
 {$ENDIF}
