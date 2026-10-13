--- lib/tts.scm	2026-10-12 23:06:43 UTC
+++ lib/tts.scm
@@ -89,7 +89,7 @@ shouldn't be spoken, but we do have to deal with them.
 
 ;;;  The program used to parse stml files
 ;;;  Needs version 1.0 to allow -D option to work
-(defvar sgml_parse_progname "nsgmls-1.0"
+(defvar sgml_parse_progname "nsgmls"
   "sgml_parse_progname
 The name of the program to use to parse SGML files.  Typically this is
 nsgml-1.0 from the sp SGML package. [see XML/SGML requirements]")
