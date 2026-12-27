--- components/proxy_config/pref_proxy_config_tracker_impl.h.orig	2026-12-22 13:31:19 UTC
+++ components/proxy_config/pref_proxy_config_tracker_impl.h
@@ -27,7 +27,7 @@
 #endif  // BUILDFLAG(ENTERPRISE_PROXY)
 
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || \
-    BUILDFLAG(IS_ANDROID)
+    BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
 #include "base/scoped_observation.h"
 #include "components/policy/core/common/policy_service.h"
 #endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) ||
@@ -120,7 +120,7 @@ class PROXY_CONFIG_EXPORT PrefProxyConfigTrackerImpl
       public enterprise_net::EnterpriseProxyService::Observer
 #endif  // BUILDFLAG(ENTERPRISE_PROXY)
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || \
-    BUILDFLAG(IS_ANDROID)
+    BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
     ,
       public policy::PolicyService::ProviderUpdateObserver
 #endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) ||
@@ -207,7 +207,7 @@ class PROXY_CONFIG_EXPORT PrefProxyConfigTrackerImpl
 #endif  // BUILDFLAG(ENTERPRISE_PROXY)
 
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || \
-    BUILDFLAG(IS_ANDROID)
+    BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
   // policy::PolicyService::ProviderUpdateObserver implementation:
   void OnProviderUpdatePropagated(
       policy::ConfigurationPolicyProvider* provider) override;
@@ -259,7 +259,7 @@ class PROXY_CONFIG_EXPORT PrefProxyConfigTrackerImpl
   base::ThreadChecker thread_checker_;
 
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || \
-    BUILDFLAG(IS_ANDROID)
+    BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
   base::ScopedObservation<policy::PolicyService,
                           policy::PolicyService::ProviderUpdateObserver>
       policy_service_observation_{this};
