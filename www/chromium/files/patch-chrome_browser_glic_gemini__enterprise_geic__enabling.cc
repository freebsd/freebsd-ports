--- chrome/browser/glic/gemini_enterprise/geic_enabling.cc.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/glic/gemini_enterprise/geic_enabling.cc
@@ -107,7 +107,7 @@ GURL CanonicalizeGuestUrl(const GURL& input_url) {
 const policy::PolicyMap::Entry* GetGeminiEnterpriseUrlPolicyEntry(
     Profile* profile) {
 #if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || \
-    BUILDFLAG(IS_CHROMEOS)
+    BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
   if (!profile || !profile->GetProfilePolicyConnector() ||
       !profile->GetProfilePolicyConnector()->policy_service()) {
     return nullptr;
