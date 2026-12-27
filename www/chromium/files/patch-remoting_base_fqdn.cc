--- remoting/base/fqdn.cc.orig	2026-12-22 13:31:19 UTC
+++ remoting/base/fqdn.cc
@@ -16,7 +16,7 @@
 #include "net/base/network_interfaces.h"
 #endif
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
 #include "base/strings/string_number_conversions.h"
 #include "crypto/obsolete/md5.h"
 #endif
@@ -42,7 +42,7 @@ std::string GetFqdn() {
 #endif
 }
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
 std::string GetHostHash() {
   return "host#" +
          base::HexEncodeLower(crypto::obsolete::Md5::Hash(net::GetHostName()));
