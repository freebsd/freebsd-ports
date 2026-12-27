--- backend/setup.js.orig
+++ backend/setup.js
@@ -1,5 +1,4 @@
 import { installPlugins } from "./lib/certbot.js";
-import utils from "./lib/utils.js";
 import { setup as logger } from "./logger.js";
 import authModel from "./models/auth.js";
 import certificateModel from "./models/certificate.js";
@@ -119,7 +118,12 @@
 			return true;
 		});
 
-		await installPlugins(plugins);
+		try {
+			await installPlugins(plugins);
+		} catch (err) {
+			logger.warn(`${err.message}; certificates that need a missing plugin cannot be renewed`);
+			return;
+		}
 
 		if (plugins.length) {
 			logger.info(`Added Certbot plugins ${plugins.join(", ")}`);
@@ -127,26 +131,4 @@
 	}
 };
 
-/**
- * Starts a timer to call run the logrotation binary every two days
- * @returns {Promise}
- */
-const setupLogrotation = () => {
-	const intervalTimeout = 1000 * 60 * 60 * 24 * 2; // 2 days
-
-	const runLogrotate = async () => {
-		try {
-			await utils.exec("logrotate /etc/logrotate.d/nginx-proxy-manager");
-			logger.info("Logrotate completed.");
-		} catch (e) {
-			logger.warn(e);
-		}
-	};
-
-	logger.info("Logrotate Timer initialized");
-	setInterval(runLogrotate, intervalTimeout);
-	// And do this now as well
-	return runLogrotate();
-};
-
-export default () => setupDefaultUser().then(setupDefaultSettings).then(setupCertbotPlugins).then(setupLogrotation);
+export default () => setupDefaultUser().then(setupDefaultSettings).then(setupCertbotPlugins);
