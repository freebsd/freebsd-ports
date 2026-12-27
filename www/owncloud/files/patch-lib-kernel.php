--- lib/kernel.php
+++ lib/kernel.php
@@ -556,7 +556,7 @@
 		\OC::$server->getEventLogger()->start('boot', 'Initialize');
 
 		// Don't display errors and log them
-		\error_reporting(E_ALL | E_STRICT);
+		\error_reporting(E_ALL & ~E_DEPRECATED);
 		@\ini_set('display_errors', 0);
 		@\ini_set('log_errors', 1);
 
