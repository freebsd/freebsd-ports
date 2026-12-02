--- cmake/qt6.cmake.orig	2026-11-24 15:09:49 UTC
+++ cmake/qt6.cmake
@@ -5,7 +5,7 @@ set(VITA3K_QT_COMPONENTS Core Gui Widgets Network Conc
 set(VITA3K_QT_MIN_VER 6.11.0)
 
 set(VITA3K_QT_COMPONENTS Core Gui Widgets Network Concurrent Svg Multimedia LinguistTools)
-if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
+if(CMAKE_SYSTEM_NAME STREQUAL "Linux" OR CMAKE_SYSTEM_NAME STREQUAL "FreeBSD")
 	list(APPEND VITA3K_QT_COMPONENTS GuiPrivate)
 endif()
 
@@ -42,7 +42,7 @@ target_link_libraries(vita3k_qt6 INTERFACE
 	Qt6::Multimedia
 )
 
-if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND TARGET Qt6::GuiPrivate)
+if((CMAKE_SYSTEM_NAME STREQUAL "Linux" OR CMAKE_SYSTEM_NAME STREQUAL "FreeBSD") AND TARGET Qt6::GuiPrivate)
 	target_link_libraries(vita3k_qt6 INTERFACE Qt6::GuiPrivate)
 endif()
 
