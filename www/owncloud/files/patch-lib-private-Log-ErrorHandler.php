--- lib/private/Log/ErrorHandler.php
+++ lib/private/Log/ErrorHandler.php
@@ -71,6 +71,9 @@
 
 	//Recoverable errors handler
 	public static function onError($number, $message, $file, $line) {
+		if ($number === E_DEPRECATED || $number === E_USER_DEPRECATED) {
+			return;
+		}
 		// https://www.php.net/manual/en/language.operators.errorcontrol.php
 		// Prior to PHP 8.0.0, the error_reporting() called inside the
 		// custom error handler always returned 0 if the error was suppressed
