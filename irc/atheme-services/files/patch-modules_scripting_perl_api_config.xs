--- modules/scripting/perl/api/config.xs.orig	2026-12-13 16:39:01 UTC
+++ modules/scripting/perl/api/config.xs
@@ -8,7 +8,6 @@ MODULE = Atheme			PACKAGE = Atheme::ChanServ::Config
     RETVAL
 
 MODULE = Atheme			PACKAGE = Atheme::ChanServ::Config
-#include "../../../chanserv/chanserv.h"
 
 char *
 default_templates ()
