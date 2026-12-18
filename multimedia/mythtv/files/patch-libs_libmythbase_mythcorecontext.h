--- libs/libmythbase/mythcorecontext.h.orig
+++ libs/libmythbase/mythcorecontext.h
@@ -1,6 +1,8 @@
 #ifndef MYTHCORECONTEXT_H_
 #define MYTHCORECONTEXT_H_
 
+#include "mythconfig.h"
+
 #include <vector>
 
 #include <QHostAddress>
@@ -151,7 +153,11 @@
     QString GetSetting(const QString &key, const QString &defaultval = "");
     // No conversion between duration ratios. Just extract the number.
     template <typename T>
+#if HAVE_IS_DURATION_V
+        typename std::enable_if_t<std::chrono::__is_duration_v<T>, void>
+#else
         typename std::enable_if_t<std::chrono::__is_duration<T>::value, void>
+#endif
         SaveDurSetting(const QString &key, T newValue)
         { SaveSetting(key, static_cast<int>(newValue.count())); }
 
@@ -164,7 +170,11 @@
     bool GetBoolSetting(const QString &key, bool defaultval = false);
     int GetNumSetting(const QString &key, int defaultval = 0);
     template <typename T>
+#if HAVE_IS_DURATION_V
+        typename std::enable_if_t<std::chrono::__is_duration_v<T>, T>
+#else
         typename std::enable_if_t<std::chrono::__is_duration<T>::value, T>
+#endif
         GetDurSetting(const QString &key, T defaultval = T::zero())
     { return T(GetNumSetting(key, static_cast<int>(defaultval.count()))); }
     int GetBoolSetting(const QString &key, int defaultval) = delete;
