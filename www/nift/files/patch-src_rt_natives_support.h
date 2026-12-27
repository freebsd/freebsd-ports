--- src/rt/natives/support.h.orig	2026-12-27 16:24:12 UTC
+++ src/rt/natives/support.h
@@ -8,6 +8,7 @@
 
 #include <cstddef>
 #include <cstdint>
+#include <limits>
 #include <string>
 #include <string_view>
 #include <utility>
@@ -72,7 +73,7 @@ std::size_t size_mul(std::size_t a, std::size_t b) noe
 std::size_t size_mul(std::size_t a, std::size_t b) noexcept;
 // Results at or beyond this many bytes are refused whatever the budget
 // (covers kSizeOverflow and std::string's max_size()).
-inline constexpr std::size_t kMaxResultBytes = static_cast<std::size_t>(1) << 62;
+inline constexpr std::size_t kMaxResultBytes = std::size_t{1} << (std::numeric_limits<std::size_t>::digits - 2);
 // True when `bytes` more (a buffer about to be allocated, plus whatever
 // uncounted storage the caller still holds) fit the context's heap budget on
 // top of the live total. With the budget disabled (kNoHeapLimit) only the
