--- audio/nas.cc	2026-10-12 23:10:01 UTC
+++ audio/nas.cc
@@ -99,7 +99,8 @@ int play_nas_wave(EST_Wave &inwave, EST_Option &al)
     aud = AuOpenServer(auservername, 0, NULL, 0, NULL, NULL);
     if (aud == NULL) 
     {
-	cerr << "Can't access NAS server " << auservername << endl;
+	// auservername is NULL, unless -display was given
+	cerr << "Can't access NAS server " << AuServerName(auservername) << endl;
 	return -1;
     }
 
@@ -144,7 +145,7 @@ int play_nas_wave(EST_Wave &inwave, EST_Option &al)
 				 (int *) NULL, (int *) NULL, &ret);
 	if (er == NULL)
 	{
-	    cerr << "[NAS Audio] Error playing on " << auservername << endl;
+	    cerr << "[NAS Audio] Error playing on " << AuServerName(auservername) << endl;
 	    AuCloseServer(aud);
 	    return -1;
 	}
