Qt 6.9 and later use operator== in generated property setters. Preserve
qFlipper's existing behavior of always assigning incoming device information.

--- backend/flipperzero/deviceinfo.h.orig	2023-11-10 09:40:31 UTC
+++ backend/flipperzero/deviceinfo.h
@@ -31,6 +31,7 @@ public:
 
     // Needed in order to work with QVariant
     bool operator !=(const HardwareInfo &other) const { Q_UNUSED(other) return true; }
+    bool operator ==(const HardwareInfo &other) const { return !(*this != other); }
 };
 
 struct SoftwareInfo {
@@ -50,6 +51,7 @@ public:
 
     // Needed in order to work with QVariant
     bool operator !=(const SoftwareInfo &other) const { Q_UNUSED(other) return true; }
+    bool operator ==(const SoftwareInfo &other) const { return !(*this != other); }
 };
 
 struct StorageInfo {
@@ -67,6 +69,7 @@ public:
 
     // Needed in order to work with QVariant
     bool operator !=(const StorageInfo &other) const { Q_UNUSED(other) return true; }
+    bool operator ==(const StorageInfo &other) const { return !(*this != other); }
 };
 
 struct ProtobufInfo {
