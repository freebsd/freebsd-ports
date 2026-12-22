--- modules/scripting/perl/api/config.xs.orig	2017-11-05 16:47:00 UTC
+++ modules/scripting/perl/api/config.xs
@@ -8,6 +8,7 @@ MODULE = Atheme			PACKAGE = Atheme::ChanServ::Config
     RETVAL
 
 MODULE = Atheme			PACKAGE = Atheme::ChanServ::Config
+
 #include "../../../chanserv/chanserv.h"
 
 char *
