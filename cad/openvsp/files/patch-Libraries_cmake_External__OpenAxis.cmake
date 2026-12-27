--- Libraries/cmake/External_OpenAxis.cmake.orig	2026-11-22 15:46:52 UTC
+++ Libraries/cmake/External_OpenAxis.cmake
@@ -26,6 +26,7 @@ IF( NOT WIN32 )
 		URL ${CMAKE_CURRENT_SOURCE_DIR}/libressl-4.0.0.tar.gz
 		URL_HASH SHA256=4d841955f0acc3dfc71d0e3dd35f283af461222350e26843fea9731c0246a1e4
 		DOWNLOAD_EXTRACT_TIMESTAMP TRUE
+		PATCH_COMMAND sed -i "" -e "s/MATCHES \"powerpc\"/MATCHES \"^(ppc|powerpc)(le)?$\"/" -e "s/MATCHES \"ppc64\"/MATCHES \"^(ppc|powerpc)64(le)?$\"/" CMakeLists.txt
 		CMAKE_ARGS -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}
 			-DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}
 			-DCMAKE_C_FLAGS=${CMAKE_C_FLAGS}
