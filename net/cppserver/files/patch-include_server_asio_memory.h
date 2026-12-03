--- include/server/asio/memory.h.orig	2026-05-27 15:25:30 UTC
+++ include/server/asio/memory.h
@@ -93,12 +93,13 @@ class HandlerAllocator (public)
     HandlerAllocator(HandlerAllocator&&) noexcept = default;
     ~HandlerAllocator() noexcept = default;
 
+    // Fix "overload resolution selected deleted operator '='" with recent clang
     template <typename U>
-    HandlerAllocator& operator=(const HandlerAllocator<U>& alloc) noexcept
-    { _storage = alloc._storage; return *this; }
-    HandlerAllocator& operator=(const HandlerAllocator& alloc) noexcept
-    { _storage = alloc._storage; return *this; }
-    HandlerAllocator& operator=(HandlerAllocator&&) noexcept = default;
+    HandlerAllocator& operator=(const HandlerAllocator<U>&) noexcept
+    { return *this; }
+    HandlerAllocator& operator=(const HandlerAllocator&) noexcept
+    { return *this; }
+    HandlerAllocator& operator=(HandlerAllocator&&) noexcept = delete;
 
     //! Allocate a block of storage suitable to contain the given count of elements
     /*!
