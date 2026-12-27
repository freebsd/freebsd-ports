Fix build with faac >= 2.0

Backported from: https://github.com/rafael2k/darkice/pull/219

--- src/FaacEncoder.h.orig	2020-01-03 17:43:21 UTC
+++ src/FaacEncoder.h
@@ -46,7 +46,12 @@ ------------------------------------------------------
 #error configure with faac
 #endif
 
+/* faac < 2.0 (legacy faacEnc* API) does not define version macros */
+#ifndef FAAC_VERSION_MAJOR
+#define FAAC_VERSION_MAJOR 0
+#endif
 
+
 #include "Ref.h"
 #include "Exception.h"
 #include "Reporter.h"
@@ -85,7 +90,11 @@ class FaacEncoder : public AudioEncoder, public virtua
         /**
          *  The handle to the AAC encoder instance.
          */
+#if FAAC_VERSION_MAJOR >= 1
+        faac_encoder              * encoderHandle;
+#else
         faacEncHandle               encoderHandle;
+#endif
 
         /**
          *  The maximum number of input samples to supply to the encoder.
@@ -391,11 +400,21 @@ class FaacEncoder : public AudioEncoder, public virtua
         inline const char *
         getFaacVersion( void )
         {
+#if FAAC_VERSION_MAJOR >= 1
+            faac_library_info   info;
+
+            info.struct_size = sizeof(info);
+            if ( faac_get_library_info( &info) < 0 ) {
+                return "unknown";
+            }
+            return info.version;
+#else
             char      * id;
             char      * copyright;
 
             faacEncGetVersion(&id, &copyright);
             return id;
+#endif
         }
 
         /**
