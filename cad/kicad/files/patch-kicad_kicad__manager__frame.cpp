commit 7b793c02861771144db1a0ee8d075c798a013d39
Author: Seth Hillbrand <seth@kipro-pcb.com>
Date:   Mon Dec 14 10:48:09 2026 -0800

    Update PCM notification on the UI thread
    
    The PCM update callback runs on the background update thread and
    called NOTIFICATIONS_MANAGER::CreateOrUpdate, which mutates its list
    and refreshes the status bar. Queue the whole callback with CallAfter.
    
    Fixes https://gitlab.com/kicad/code/kicad/-/issues/26269

diff --git kicad/kicad_manager_frame.cpp kicad/kicad_manager_frame.cpp
index de7dc578d8..08afa6dc4d 100644
--- kicad/kicad_manager_frame.cpp
+++ kicad/kicad_manager_frame.cpp
@@ -513,27 +513,28 @@ void KICAD_MANAGER_FRAME::CreatePCM()
     m_pcm = std::make_shared<PLUGIN_CONTENT_MANAGER>(
             [this]( int aUpdateCount )
             {
-                if( Pgm().m_Quitting )
-                    return;
-
-                m_pcmUpdateCount = aUpdateCount;
-
-                if( aUpdateCount > 0 )
-                {
-                    Pgm().GetNotificationsManager().CreateOrUpdate(
-                            wxS( "pcm" ),
-                            _( "PCM Updates Available" ),
-                            wxString::Format( _( "%d package update(s) available" ), aUpdateCount ),
-                            wxT( "" ) );
-                }
-                else
-                {
-                    Pgm().GetNotificationsManager().Remove( wxS( "pcm" ) );
-                }
-
+                // Runs on the update thread so the widget updates go to the UI thread
                 CallAfter(
-                        [this]()
+                        [this, aUpdateCount]()
                         {
+                            if( Pgm().m_Quitting )
+                                return;
+
+                            m_pcmUpdateCount = aUpdateCount;
+
+                            if( aUpdateCount > 0 )
+                            {
+                                Pgm().GetNotificationsManager().CreateOrUpdate(
+                                        wxS( "pcm" ),
+                                        _( "PCM Updates Available" ),
+                                        wxString::Format( _( "%d package update(s) available" ), aUpdateCount ),
+                                        wxT( "" ) );
+                            }
+                            else
+                            {
+                                Pgm().GetNotificationsManager().Remove( wxS( "pcm" ) );
+                            }
+
                             updatePcmButtonBadge();
                         } );
             });
diff --git kicad/pcm/dialogs/dialog_pcm.cpp kicad/pcm/dialogs/dialog_pcm.cpp
index ff49bd5346..3e697e02f9 100644
--- kicad/pcm/dialogs/dialog_pcm.cpp
+++ kicad/pcm/dialogs/dialog_pcm.cpp
@@ -70,8 +70,9 @@ DIALOG_PCM::DIALOG_PCM( EDA_BASE_FRAME* parent, std::shared_ptr<PLUGIN_CONTENT_M
 
     m_defaultBitmap = KiBitmap( BITMAPS::icon_pcm );
 
-    m_pcm->SetDialogWindow( this );
+    // The update thread must be gone before it can see the dialog and build UI on its own thread
     m_pcm->StopBackgroundUpdate();
+    m_pcm->SetDialogWindow( this );
 
     m_gridPendingActions->PushEventHandler( new GRID_TRICKS( m_gridPendingActions ) );
 
diff --git kicad/pcm/pcm.cpp kicad/pcm/pcm.cpp
index 2c814a50d7..2768301aa5 100644
--- kicad/pcm/pcm.cpp
+++ kicad/pcm/pcm.cpp
@@ -1282,17 +1282,15 @@ std::unordered_map<wxString, wxBitmap> PLUGIN_CONTENT_MANAGER::GetInstalledPacka
 
 struct UPDATE_CANCELLER
 {
-    UPDATE_CANCELLER( std::shared_ptr<BACKGROUND_JOB>& aJob ) : m_jobToCancel( aJob ) {};
+    UPDATE_CANCELLER( const std::shared_ptr<BACKGROUND_JOB>& aJob ) : m_jobToCancel( aJob ) {};
     ~UPDATE_CANCELLER()
     {
         if( m_jobToCancel )
-        {
             Pgm().GetBackgroundJobMonitor().Remove( m_jobToCancel );
-            m_jobToCancel.reset();
-        }
     }
 
-    std::shared_ptr<BACKGROUND_JOB>& m_jobToCancel;
+    // A copy, since the owner may read its own pointer while this thread winds down
+    std::shared_ptr<BACKGROUND_JOB> m_jobToCancel;
 };
 
 
@@ -1382,6 +1380,7 @@ void PLUGIN_CONTENT_MANAGER::StopBackgroundUpdate()
             m_updateBackgroundJob->m_reporter->Cancel();
 
         m_updateThread.join();
+        m_updateBackgroundJob.reset();
     }
 }
 
