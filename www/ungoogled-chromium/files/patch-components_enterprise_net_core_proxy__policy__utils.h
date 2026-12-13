--- components/enterprise/net/core/proxy_policy_utils.h.orig	2026-12-02 00:03:02 UTC
+++ components/enterprise/net/core/proxy_policy_utils.h
@@ -17,7 +17,7 @@ namespace enterprise_net {
 namespace enterprise_net {
 
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || \
-    BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_IOS)
+    BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_IOS) || BUILDFLAG(IS_BSD)
 // Returns true if the browser/device is managed (either via CBCM device
 // affiliation IDs or trusted OS/platform management such as EMM/MDM/AD).
 // Trusted OS/platform management only counts when the
