--- src/ui/mainwindow.cpp.orig	2026-12-21 10:38:39 UTC
+++ src/ui/mainwindow.cpp
@@ -15,6 +15,7 @@
  *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
  */
 
+#include <QRegExp>
 #include "mainwindow.h"
 #include "ui_mainwindow.h"
 #include "convertlist.h"
@@ -44,10 +45,13 @@
 #include <QCloseEvent>
 #include <QTimer>
 #include <QSignalMapper>
+#include <QActionGroup>
 #include <QPushButton>
 #include <QDebug>
 #include <QUrl>
 
+#define DATA_PATH "%%DATADIR%%"
+
 MainWindow::MainWindow(QWidget *parent, const QStringList& fileList) :
     QMainWindow(parent),
     ui(new Ui::MainWindow),
@@ -673,7 +677,9 @@ int MainWindow::get_poweroff_behavior()
 bool MainWindow::load_presets()
 {
     // The default preset file is located in <datapath>/presets.xml
-    QString default_preset_file = QDir(Paths::dataPath()).absoluteFilePath("presets.xml");
+    //QString default_preset_file = QDir(Paths::dataPath()).absoluteFilePath("presets.xml");
+    QString app_path = QString(DATA_PATH);
+    QString default_preset_file = QDir(app_path).absoluteFilePath("presets.xml");
 
     QString local_preset_file;
     if (!Constants::getBool("Portable")) { // non-portable app
