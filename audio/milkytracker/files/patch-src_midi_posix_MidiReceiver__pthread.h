-- fix build failure with rtmidi-6.1.0
-- reference: issue ignored by the upstream: https://github.com/milkytracker/MilkyTracker/issues/424

--- src/midi/posix/MidiReceiver_pthread.h.orig	2025-06-18 20:53:16 UTC
+++ src/midi/posix/MidiReceiver_pthread.h
@@ -33,7 +33,7 @@
 
 #include <vector>
 
-class RtMidiIn;
+#include <rtmidi/RtMidi.h>
 
 class MidiReceiver
 {
