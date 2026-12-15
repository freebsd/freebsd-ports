--- backend/routes/nginx/certificates.js.orig
+++ backend/routes/nginx/certificates.js
@@ -1,3 +1,4 @@
+import fs from "node:fs";
 import express from "express";
 import dnsPlugins from "../../certbot/dns-plugins.json" with { type: "json" };
 import internalCertificate from "../../internal/certificate.js";
@@ -323,7 +324,9 @@
 			const result = await internalCertificate.download(res.locals.access, {
 				id: Number.parseInt(req.params.certificate_id, 10),
 			});
-			res.status(200).download(result.fileName);
+			res.status(200).download(result.fileName, () => {
+				fs.rmSync(result.fileName, { force: true });
+			});
 		} catch (err) {
 			debug(logger, `${req.method.toUpperCase()} ${req.path}: ${err}`);
 			next(err);
