--- remoting/base/fqdn.h.orig	2026-12-22 13:31:19 UTC
+++ remoting/base/fqdn.h
@@ -14,7 +14,7 @@ namespace remoting {
 // Returns the FQDN (AKA "hostname" in net/base) of the machine.
 extern std::string GetFqdn();
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
 // Returns a string that can be used to construct a host config file name, e.g.
 // "host#1234567890aabbccddeeff1234567890".
 // DEPRECATED: This should only be used for the single-process host for
