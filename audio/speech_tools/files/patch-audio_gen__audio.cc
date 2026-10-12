--- audio/gen_audio.cc	2026-10-12 22:52:30 UTC
+++ audio/gen_audio.cc
@@ -53,11 +53,15 @@ using namespace std;
 
 using namespace std;
 
+#if 0 /* No /dev/audio on FreeBSD, whose OSS support is always built */
 static int play_sunau_wave(EST_Wave &inwave, EST_Option &al);
+#endif
 static int play_socket_wave(EST_Wave &inwave, EST_Option &al);
 static int play_aucomm_wave(EST_Wave &inwave, EST_Option &al);
 
+#if 0
 static int record_sunau_wave(EST_Wave &wave, EST_Option &al);
+#endif
 
 int play_wave(EST_Wave &inwave, EST_Option &al)
 {
@@ -120,8 +124,10 @@ int play_wave(EST_Wave &inwave, EST_Option &al)
 	return play_pulse_wave(*toplay,al);
     else if (upcase(protocol) == "ESDAUDIO")
 	return play_esd_wave(*toplay,al);
+#if 0
     else if (upcase(protocol) == "SUNAUDIO")
 	return play_sunau_wave(*toplay,al);
+#endif
     else if (upcase(protocol) == "SUN16AUDIO")
 	return play_sun16_wave(*toplay,al);
     else if ((upcase(protocol) == "FREEBSD16AUDIO") ||
@@ -223,6 +229,7 @@ static int play_aucomm_wave(EST_Wave &inwave, EST_Opti
     return r;
 }
 
+#if 0
 static int play_sunau_wave(EST_Wave &inwave, EST_Option &al)
 {
     // Play wave through /dev/audio using 8K ulaw encoding
@@ -245,19 +252,23 @@ static int play_sunau_wave(EST_Wave &inwave, EST_Optio
 
 }
 
+#endif
+
 EST_String options_supported_audio(void)
 {
     // returns list of supported audio types
     EST_String audios = "";
 
+#if 0
     audios += "sunaudio";  // we always support this in spite of the hardware
+#endif
 
-    audios += " audio_command";
+    audios += "audio_command";
     if (nas_supported)
 	audios += " netaudio";
-    else if (pulse_supported)
+    if (pulse_supported)
 	audios += " pulseaudio";
-    else if (esd_supported)
+    if (esd_supported)
 	audios += " esdaudio";
     if (sun16_supported)
 	audios += " sun16audio";
@@ -330,8 +341,10 @@ int record_wave(EST_Wave &wave, EST_Option &al)
     else if ((upcase(protocol) == "FREEBSD16AUDIO") ||
 	     (upcase(protocol) == "LINUX16AUDIO"))
 	return record_linux_wave(wave,al);
+#if 0
     else if (upcase(protocol) == "SUNAUDIO")
 	return record_sunau_wave(wave,al);
+#endif
     else
     {
 	cerr << "NA_RECORD: \"" << protocol << 
@@ -340,6 +353,7 @@ int record_wave(EST_Wave &wave, EST_Option &al)
     }
 }
 
+#if 0
 static int record_sunau_wave(EST_Wave &wave, EST_Option &al)
 {
     int num_samples,i,r,n;
@@ -390,4 +404,5 @@ static int record_sunau_wave(EST_Wave &wave, EST_Optio
     wfree(ulawwave);
     return 0;
 }
+#endif
 
