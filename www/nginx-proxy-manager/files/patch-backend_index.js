--- backend/index.js.orig
+++ backend/index.js
@@ -30,8 +30,8 @@
 				internalIpRanges.initTimer();
 			}
 
-			const server = app.listen(3000, () => {
-				logger.info(`Backend PID ${process.pid} listening on port 3000 ...`);
+			const server = app.listen(3000, "127.0.0.1", () => {
+				logger.info(`Backend PID ${process.pid} listening on 127.0.0.1:3000 ...`);
 
 				process.on("SIGTERM", () => {
 					logger.info(`PID ${process.pid} received SIGTERM`);
