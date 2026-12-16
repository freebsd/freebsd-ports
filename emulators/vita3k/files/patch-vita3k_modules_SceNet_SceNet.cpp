--- vita3k/modules/SceNet/SceNet.cpp.orig	2026-12-10 02:12:22 UTC
+++ vita3k/modules/SceNet/SceNet.cpp
@@ -33,6 +33,10 @@
 #include <net/if.h>
 #endif
 
+#if defined(__FreeBSD__)
+#include <sys/sockio.h>
+#endif
+
 #include <util/tracy.h>
 TRACY_MODULE_NAME(SceNet);
 
@@ -346,9 +350,15 @@ EXPORT(int, sceNetGetMacAddress, SceNetEtherAddr *addr
 
     if (ifr.ifr_flags & IFF_LOOPBACK)
         RET_NET_ERRNO(SCE_NET_ERROR_EINVAL);
+#if defined(__linux__)
     if (ioctl(sock, SIOCGIFHWADDR, &ifr) == -1)
         RET_NET_ERRNO(SCE_NET_ERROR_EINVAL);
     memcpy(addr->data, ifr.ifr_hwaddr.sa_data, 6);
+#elif defined(__FreeBSD__)
+    if (ioctl(sock, SIOCGHWADDR, &ifr) == -1)
+        RET_NET_ERRNO(SCE_NET_ERROR_EINVAL);
+    memcpy(addr->data, ifr.ifr_addr.sa_data, 6);
+#endif
 #elif defined(__APPLE__)
     char hint[IFNAMSIZ] = {};
     if (selected_addr.name.rfind("en", 0) != 0)
