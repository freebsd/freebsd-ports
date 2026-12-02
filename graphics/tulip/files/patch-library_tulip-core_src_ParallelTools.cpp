--- library/tulip-core/src/ParallelTools.cpp.orig	2026-11-27 08:41:03 UTC
+++ library/tulip-core/src/ParallelTools.cpp
@@ -83,7 +83,6 @@ static OpenMPDefaultOptions openMpDefaultOptions;
 #else
 
 #include <condition_variable>
-#include <tulip/tlphash.h>
 #include <tulip/IdManager.h>
 
 #endif
