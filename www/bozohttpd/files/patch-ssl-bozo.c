--- ssl-bozo.c.orig	2026-05-03 21:54:07 UTC
+++ ssl-bozo.c
@@ -76,7 +76,7 @@ typedef struct sslinfo_t {
 	char			*ciphers;
 } sslinfo_t;
 
-/* Default to TLS 1.3. */
+/* Default to TLS 1.2. */
 struct {
 	unsigned	proto;
 	const char	*name;
@@ -96,7 +96,7 @@ bozo_ssl_proto(const char *name)
 		for (i = 0; protos[i].proto != 0; i++)
 			if (strcasecmp(name, protos[i].name) == 0)
 				return protos[i].proto;
-	return TLS1_1_VERSION;
+	return TLS1_2_VERSION;
 }
 
 static const char *
