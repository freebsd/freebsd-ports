--- components/enterprise/net/core/proxy_policy_utils.cc.orig	2026-12-02 00:03:02 UTC
+++ components/enterprise/net/core/proxy_policy_utils.cc
@@ -21,7 +21,7 @@ namespace enterprise_net {
 namespace enterprise_net {
 
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || \
-    BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_IOS)
+    BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_IOS) || BUILDFLAG(IS_BSD)
 namespace {
 
 bool IsAffiliationEnforcedOnPlatformManagedDevices() {
