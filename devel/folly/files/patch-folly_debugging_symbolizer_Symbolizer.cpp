--- folly/debugging/symbolizer/Symbolizer.cpp.orig	2026-12-14 13:29:31 UTC
+++ folly/debugging/symbolizer/Symbolizer.cpp
@@ -439,7 +439,7 @@ size_t Symbolizer::symbolize(
             // Get the unrelocated, ELF-relative address by normalizing via the
             // address at which the object is loaded.
             auto const eaddr = static_cast<ElfAddr>(addr);
-            auto const maddr = lmap->l_addr;
+            auto const maddr = reinterpret_cast<ElfAddr>(lmap->l_addr);
             auto const adjusted = eaddr < maddr ? ~ElfAddr(0) : eaddr - maddr;
             if (!containedInExecutableSegment(*elfFile, adjusted)) {
               return {}; // Not in this object, retry against the next one.
