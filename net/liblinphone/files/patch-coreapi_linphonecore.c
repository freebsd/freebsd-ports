--- coreapi/linphonecore.c.orig	2026-11-05 10:10:34 UTC
+++ coreapi/linphonecore.c
@@ -924,7 +924,7 @@
	}
 }

-#if (!__ANDROID__ && !__APPLE__) || (__ANDROID__ && __ANDROID_API__ < 21)
+#if (!__ANDROID__ && !__APPLE__ && !__FreeBSD__) || (__ANDROID__ && __ANDROID_API__ < 21)
 static const char *getprogname() {
 #if defined(__GLIBC__)
 	return program_invocation_short_name;
@@ -1779,7 +1779,12 @@
 }

 static void certificates_config_read(LinphoneCore *lc) {
+#if defined(__FreeBSD__)
+	/* Use the base system trust store maintained by certctl(8) instead of a bundled snapshot. */
+	string rootCaPath = "/etc/ssl/cert.pem";
+#else
	string rootCaPath = static_cast<PlatformHelpers *>(lc->platform_helper)->getDataResource("rootca.pem");
+#endif
	const char *rootca = linphone_config_get_string(lc->config, "sip", "root_ca", nullptr);

	// If rootca is not existing anymore, we try data_resources_dir/rootca.pem else default from belle-sip
