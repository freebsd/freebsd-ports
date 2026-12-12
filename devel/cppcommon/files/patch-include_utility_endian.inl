--- include/utility/endian.inl.orig	2026-02-27 14:10:30 UTC
+++ include/utility/endian.inl
@@ -10,12 +10,16 @@ inline bool Endian::IsBigEndian()
 
 inline bool Endian::IsBigEndian()
 {
+#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
+    return true;
+#else
     return false;
+#endif
 }
 
 inline bool Endian::IsLittleEndian()
 {
-    return true;
+    return !IsBigEndian();
 }
 
 inline size_t Endian::ReadBigEndian(const void* buffer, int16_t& value)
