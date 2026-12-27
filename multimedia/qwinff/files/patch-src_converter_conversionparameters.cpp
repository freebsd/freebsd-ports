--- src/converter/conversionparameters.cpp.orig	2026-12-21 10:38:39 UTC
+++ src/converter/conversionparameters.cpp
@@ -15,6 +15,8 @@
  *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
  */
 
+#include <QRegExp>
+#include <QRegularExpression>
 #include "conversionparameters.h"
 #include "mediaprobe.h"
 #include <QStringList>
@@ -53,14 +55,14 @@ int parseFFmpegArguments(QStringList& ar
 #define CHECK_OPTION_2_METHOD(argument, property, convertmethod) \
     else if (arg == argument) do { \
         QString nextarg = args[index+1]; \
-        nextarg.replace(QRegExp("[a-z]"), ""); /* remove units */ \
+        nextarg.replace(QRegularExpression("[a-z]"), ""); /* remove units */ \
         result.property = nextarg.convertmethod(); \
         used_arg_count = 2; } while (0)
 
 #define CHECK_OPTION_2_FUNCTION(argument, property, convertfunction) \
     else if (arg == argument) do { \
         QString nextarg = args[index+1]; \
-        nextarg.replace(QRegExp("[a-z]"), ""); /* remove units */ \
+        nextarg.replace(QRegularExpression("[a-z]"), ""); /* remove units */ \
         result.property = convertfunction(nextarg); \
         used_arg_count = 2; } while (0)
 
@@ -135,7 +137,7 @@ ConversionParameters
 ConversionParameters::fromFFmpegParameters(const QString &params_str)
 {
     ConversionParameters result;
-    QStringList args = params_str.split(" ", QString::SkipEmptyParts);
+    QStringList args = params_str.split(" ", Qt::SkipEmptyParts);
 
     for (int i=0; i<args.size();) {
         int used_arg_count = parseFFmpegArguments(args, i, result);
