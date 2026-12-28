--- core/src/plugins/stored/scsitapealert/scsitapealert-sd.cc.orig	2026-12-16 08:10:14.000000000 -0800
+++ core/src/plugins/stored/scsitapealert/scsitapealert-sd.cc	2026-12-21 22:39:45.961096000 -0800
@@ -54,10 +54,10 @@
         "Possible cause: %s\n";
 
   constexpr const char* print_msg
-      = "TapeAlert on device \"%s\" with volume \"%s\" from jobid %lu: "
+      = "TapeAlert on device \"%s\" with volume \"%s\" from jobid %llu: "
         "[%u] %s\n";
   constexpr const char* print_msg_novol
-      = "TapeAlert on device \"%s\" from jobid %lu: [%u] %s\n";
+      = "TapeAlert on device \"%s\" from jobid %llu: [%u] %s\n";
 
   const uint64_t jobid{jcr ? jcr->JobId : 0};
 
@@ -66,11 +66,11 @@
       if (volume && volume[0] != '\0') {
         Jmsg(jcr, flag.type, 0, job_msg, device, volume, flag.no, flag.name,
              flag.message, flag.cause);
-        Pmsg0(-1, print_msg, device, volume, jobid, flag.no, flag.name);
+        Pmsg0(-1, print_msg, device, volume, (unsigned long long)jobid, flag.no, flag.name);
       } else {
         Jmsg(jcr, flag.type, 0, job_msg_novol, device, flag.no, flag.name,
              flag.message, flag.cause);
-        Pmsg0(-1, print_msg_novol, device, jobid, flag.no, flag.name);
+        Pmsg0(-1, print_msg_novol, device, (unsigned long long)jobid, flag.no, flag.name);
       }
     }
   }
