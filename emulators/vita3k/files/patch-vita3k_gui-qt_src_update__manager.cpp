--- vita3k/gui-qt/src/update_manager.cpp.orig	2026-12-10 02:12:22 UTC
+++ vita3k/gui-qt/src/update_manager.cpp
@@ -306,43 +306,9 @@ void UpdateManager::check_for_updates(const updater::U
 }
 
 void UpdateManager::check_for_updates(const updater::UpdateCheckMode mode, QWidget *parent) {
-    if (m_restart_pending) {
-        if (mode == updater::UpdateCheckMode::ManualInteractive) {
-            m_parent_widget = parent;
-            prompt_restart();
-        }
-        return;
-    }
-
-    if (m_download_reply) {
-        if (mode == updater::UpdateCheckMode::ManualInteractive)
-            QMessageBox::information(parent, tr_update("Check for Updates"), tr_update("An update download is already running."));
-        return;
-    }
-
-    if (m_worker_thread) {
-        if (mode == updater::UpdateCheckMode::ManualInteractive)
-            QMessageBox::information(parent, tr_update("Check for Updates"), tr_update("An update check is already running."));
-        return;
-    }
-
-    m_parent_widget = parent;
-
-    if (mode == updater::UpdateCheckMode::ManualInteractive) {
-        auto *dialog = new QProgressDialog(tr_update("Checking for updates..."), QString(), 0, 0, parent);
-        dialog->setWindowTitle(tr_update("Check for Updates"));
-        dialog->setWindowModality(Qt::WindowModal);
-        dialog->setMinimumDuration(0);
-        dialog->setCancelButton(nullptr);
-        dialog->show();
-        m_progress_dialog = dialog;
-    }
-
-    start_worker([this, mode]() {
-        const updater::UpdateCheckResult result = build_check_result();
-        QMetaObject::invokeMethod(
-            this, [this, mode, result]() { handle_check_result(mode, result); }, Qt::QueuedConnection);
-    });
+    // Update checks are disabled in this build; upgrades are handled by the system package manager.
+    Q_UNUSED(mode)
+    Q_UNUSED(parent)
 }
 
 void UpdateManager::review_pending_update(QWidget *parent) {
