--- backend/internal/nginx.js.orig
+++ backend/internal/nginx.js
@@ -130,7 +130,7 @@
 	 */
 	test: () => {
 		debug(logger, "Testing Nginx configuration");
-		return utils.execFile("/usr/sbin/nginx", ["-t", "-g", "error_log off;"]);
+		return utils.execFile("%%LOCALBASE%%/sbin/nginx", ["-c", "%%ETCDIR%%/nginx.conf", "-e", "/data/logs/fallback_error.log", "-t", "-g", "error_log /dev/null;"]);
 	},
 
 	/**
@@ -139,7 +139,7 @@
 	reload: () => {
 		return internalNginx.test().then(() => {
 			logger.info("Reloading Nginx");
-			return utils.execFile("/usr/sbin/nginx", ["-s", "reload"]);
+			return utils.execFile("%%LOCALBASE%%/sbin/nginx", ["-c", "%%ETCDIR%%/nginx.conf", "-e", "/data/logs/fallback_error.log", "-s", "reload"]);
 		});
 	},
 
