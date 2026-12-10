--- net/base/features.cc.orig	2026-12-10 03:04:15 UTC
+++ net/base/features.cc
@@ -41,7 +41,7 @@ BASE_FEATURE(kAsyncDns,
 
 BASE_FEATURE(kAsyncDns,
 #if BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_ANDROID) || \
-    BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX)
+    BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
              base::FEATURE_ENABLED_BY_DEFAULT
 #else
              base::FEATURE_DISABLED_BY_DEFAULT
@@ -554,7 +554,7 @@ BASE_FEATURE(kSimdutfBase64Support,
              base::FEATURE_DISABLED_BY_DEFAULT);
 
 BASE_FEATURE(kSimdutfBase64Support,
-#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
              base::FEATURE_ENABLED_BY_DEFAULT
 #else
              base::FEATURE_DISABLED_BY_DEFAULT
@@ -911,7 +911,7 @@ BASE_FEATURE(kQuicUseReadMultiple,
 
 BASE_FEATURE(kQuicUseReadMultiple,
 #if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || \
-     BUILDFLAG(IS_ANDROID)) &&                        \
+     BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)) &&   \
     !BUILDFLAG(CRONET_BUILD)
              // Only Linux, ChromeOS, and Android implement batched recvmmsg()
              // in UDPSocketPosix::ReadMultiple(). Cronet is still running its
