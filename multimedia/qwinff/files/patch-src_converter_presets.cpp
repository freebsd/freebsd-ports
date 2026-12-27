--- src/converter/presets.cpp.orig	2026-12-21 10:38:39 UTC
+++ src/converter/presets.cpp
@@ -15,6 +15,7 @@
  *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
  */
 
+#include <QRegExp>
 #include "presets.h"
 #include "ffmpeginterface.h"
 #include "../services/versioncompare.h"
@@ -195,7 +196,7 @@ QString Presets::Private::getVersionAttr
 {
     QString version;
     foreach (QXmlStreamAttribute attr, attrs) {
-        if (attr.name() == "version") {
+        if (attr.name() == QLatin1String("version")) {
             version = attr.value().toString();
             break;
         }
@@ -238,7 +239,7 @@ bool Presets::readFromFile(const char *f
 bool Presets::getExtensions(QList<QString> &target) const
 {
     QList<Preset> presetList = p->presets.values();
-    qSort(presetList); // sort presets by id
+    std::sort(presetList.begin(), presetList.end()); // sort presets by id
 
     target.clear();
     QString extension("");
@@ -249,9 +250,9 @@ bool Presets::getExtensions(QList<QStrin
         }
     }
     // remove duplicate entries
-    target = target.toSet().toList();
+    target.removeDuplicates();
     // sort target
-    qSort(target);
+    std::sort(target.begin(), target.end());
     return true;
 }
 
