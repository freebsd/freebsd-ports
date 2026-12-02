--- lsyncd.c.orig	2026-12-02 20:25:52 UTC
+++ lsyncd.c
@@ -1737,6 +1737,18 @@ l_configure( lua_State *L )
 			openlog( log_ident, 0, settings.log_facility );
 		}
 
+#ifdef __FreeBSD__
+		if( !settings.nodaemon )
+		{
+			// With FreeBSD, daemonizing is already done before
+			// open_inotify; only the pidfile has to be written here.
+			logstring( "Normal", "--- Startup, daemonizing ---" );
+			if( settings.pidfile )
+			{
+				write_pidfile( L, settings.pidfile );
+			}
+		}
+#endif
 		if( !settings.nodaemon && !is_daemon )
 		{
 			logstring( "Normal", "--- Startup, daemonizing ---" );
@@ -2665,6 +2677,10 @@ main1( int argc, char *argv[] )
 
 	int argp = 1;
 
+#ifdef __FreeBSD__
+	bool call_daemonize = true;
+#endif
+
 	// load Lua
 	L = luaL_newstate( );
 
@@ -2714,6 +2730,14 @@ main1( int argc, char *argv[] )
 
 		while( i < argc )
 		{
+#ifdef __FreeBSD__
+			if( !strcmp( argv[ i ], "-nodaemon" ) )
+			{
+				call_daemonize = false;
+				i++;
+				continue;
+			}
+#endif
 			if(
 				strcmp( argv[ i ], "-log"  ) &&
 				strcmp( argv[ i ], "--log" )
@@ -3029,6 +3053,15 @@ main1( int argc, char *argv[] )
 		}
 	}
 
+#ifdef __FreeBSD__
+	// libinotify runs a worker thread, which does not survive fork(),
+	// so daemonize before open_inotify.
+	if( call_daemonize )
+	{
+		daemonize( L, NULL );
+	}
+#endif
+
 #ifdef WITH_INOTIFY
 	open_inotify( L );
 #endif
