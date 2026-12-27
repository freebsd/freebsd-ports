-- Prevent network access during build by pointing FetchContent to local
-- vendored sources provided by FreeBSD ports GH_TUPLE.

--- cmake/targets/libminizinc_parser.cmake.orig	2026-12-15 15:12:11 UTC
+++ cmake/targets/libminizinc_parser.cmake
@@ -114,9 +114,11 @@ FetchContent_Declare(tree-sitter
   endif()

 FetchContent_Declare(tree-sitter
+  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/_deps/tree-sitter-src
   URL https://github.com/tree-sitter/tree-sitter/archive/refs/tags/v0.26.12.tar.gz
   URL_HASH SHA256=428e2b182fe38eddc100d8bd851e47c96921a69281b66abafc25ba4b0aaeeeab)
 FetchContent_Declare(tree_feller
+  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/_deps/tree_feller-src
   URL https://github.com/Dekker1/tree-feller/archive/refs/tags/v0.1.1.tar.gz
   URL_HASH SHA256=4a6b463da95ec6a9a1014732df6e77dabdb5e20c95cd9005107d1d4596e92cf9)
 FetchContent_MakeAvailable(tree-sitter tree_feller)
