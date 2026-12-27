--- base/trace_event/memory_dump_manager.cc.orig	2026-12-22 13:31:19 UTC
+++ base/trace_event/memory_dump_manager.cc
@@ -86,7 +86,7 @@ const char* const MemoryDumpManager::kSystemAllocatorP
 #if defined(MALLOC_MEMORY_TRACING_SUPPORTED)
     MallocDumpProvider::kSuballocationTarget;
 #else
-    nullptr;
+    "";
 #endif
 
 // static
