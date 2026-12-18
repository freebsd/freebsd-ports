--- libs/libmythtv/playgroup.h.orig
+++ libs/libmythtv/playgroup.h
@@ -1,6 +1,12 @@
 #ifndef PLAYGROUP_H
 #define PLAYGROUP_H
 
+#if __has_include("libmythbase/mythconfig.h")
+#include "libmythbase/mythconfig.h"
+#else
+#include "mythconfig.h"
+#endif
+
 #include <QStringList>
 
 #include "libmythui/standardsettings.h"
@@ -17,7 +23,11 @@
     static int GetSetting(const QString &name, const QString &field,
                           int defval);
     template <typename T>
+#if HAVE_IS_DURATION_V
+        static std::enable_if_t<std::chrono::__is_duration_v<T>, T>
+#else
         static std::enable_if_t<std::chrono::__is_duration<T>::value, T>
+#endif
         GetDurSetting(const QString &name, const QString &field, T defval)
     { return T(GetSetting(name, field, static_cast<int>(defval.count()))); }
 };
