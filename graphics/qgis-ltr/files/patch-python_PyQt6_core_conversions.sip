Fix build with PyQt >= 6.12.0

Ref: https://github.com/qgis/QGIS/pull/68119/

--- python/PyQt6/core/conversions.sip.orig	2026-11-20 12:11:33 UTC
+++ python/PyQt6/core/conversions.sip
@@ -1243,7 +1243,7 @@ template <TYPE>
 };
 
 template <TYPE>
-%MappedType std::unique_ptr< TYPE > /NoRelease,AllowNone,TypeHint="Optional[TYPE]",TypeHintValue="TYPE"/
+%MappedType std::unique_ptr< TYPE > /Movable,NoRelease,AllowNone,TypeHint="Optional[TYPE]",TypeHintValue="TYPE"/
 {
 %TypeHeaderCode
 #include <memory>
@@ -2125,6 +2125,7 @@ template<TYPE>
 %End
 };
 
+%If (SIP_NEEDS_CONVERSION_QMAP_INT_INT)
 %MappedType QMap<int, int>
 {
   %TypeHeaderCode
@@ -2202,6 +2203,7 @@ template<TYPE>
   return sipGetState(sipTransferObj);
   %End
 };
+%End
 
 template<TYPE1, TYPE2>
 %MappedType QMap<TYPE1, TYPE2*>
