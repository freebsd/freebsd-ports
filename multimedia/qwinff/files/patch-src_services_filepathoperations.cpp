--- src/services/filepathoperations.cpp.orig	2026-12-21 10:38:39 UTC
+++ src/services/filepathoperations.cpp
@@ -15,6 +15,7 @@
  *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
  */
 
+#include <QRandomGenerator>
 #include "filepathoperations.h"
 #include <QCoreApplication>
 
@@ -62,7 +63,7 @@ QString FilePathOperations::GenerateTemp
     do {
         // Generate temporary file name.
         result = QString("%1-%2-temp-%3.%4").arg(filename)
-                .arg(qrand()).arg(QCoreApplication::applicationPid())
+                .arg(QRandomGenerator::global()->generate()).arg(QCoreApplication::applicationPid())
                 .arg(QFileInfo(filename).suffix());
     } while (QFileInfo(result).exists()); // Regenerate if exists.
 
