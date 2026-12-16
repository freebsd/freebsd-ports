--- backend/internal/certificate.js.orig
+++ backend/internal/certificate.js
@@ -22,7 +22,7 @@
 const letsencryptConfig = "/etc/letsencrypt.ini";
 const certbotCommand = "certbot";
 const certbotLogsDir = "/data/logs";
-const certbotWorkDir = "/tmp/letsencrypt-lib";
+const certbotWorkDir = "%%NPM_RUNDIR%%/letsencrypt-lib";
 
 // Certbot output lines that say nothing about why a request failed
 const certbotNoise = [
@@ -517,7 +517,7 @@
 				.map((fn) => fs.realpathSync(path.join(zipDirectory, fn)));
 
 			const downloadName = `npm-${data.id}-${Date.now()}.zip`;
-			const opName = `/tmp/${downloadName}`;
+			const opName = `%%NPM_RUNDIR%%/${downloadName}`;
 
 			await internalCertificate.zipFiles(certFiles, opName);
 			debug(logger, "zip completed : ", opName);
@@ -707,7 +707,7 @@
 	 * @returns {Promise}
 	 */
 	writeCustomCert: async (certificate) => {
-		logger.info("Writing Custom Certificate:", certificate);
+		logger.info(`Writing Custom Certificate #${certificate.id}`);
 
 		const dir = `/data/custom_ssl/npm-${certificate.id}`;
 
