--- lib/init.scm	2026-10-12 23:06:43 UTC
+++ lib/init.scm
@@ -42,6 +42,11 @@
   "home-directory
    Place looked at for .festivalrc etc.")
 
+;;;  System-wide startup initialization, a chance to set various
+;;;  variables to a local setting e.g. lexdir, voices_dir etc etc.
+(if (probe_file (path-append sysconfdir "festivalvars.scm"))
+    (load (path-append sysconfdir "festivalvars.scm")))
+
 ;;;  User startup initialization, can be used to override load-path
 ;;;  to allow alternate basic modules to be loaded.
 (if (probe_file (path-append home-directory ".siodvarsrc"))
@@ -50,11 +55,6 @@
 (if (probe_file (path-append home-directory ".festivalvarsrc"))
     (load (path-append home-directory ".festivalvarsrc")))
 
-;;;  A chance to set various variables to a local setting e.g.
-;;;  lexdir, voices_dir audio etc etc.
-(if (probe_file (path-append libdir "sitevars.scm"))
-    (load (path-append libdir "sitevars.scm")))
-
 ;;; CSTR siod extensions
 (require 'cstr)
 
@@ -100,7 +100,7 @@
  (t  ;; can't find direct support so guess that /dev/audio for 8k ulaw exists
   (Parameter.def 'Audio_Method 'sunaudio)))
 ;;;  If you have an external program to play audio add its definition
-;;;  in siteinit.scm
+;;;  in festival.scm in sysconfdir
 
 ;;; The audio spooler doesn't work under Windows so redefine audio_mode
 (if (member 'mplayeraudio *modules*)
@@ -137,8 +137,8 @@
 ;;;
 ;;;  Local site initialization, if the file exists load it
 ;;;
-(if (probe_file (path-append libdir "siteinit.scm"))
-    (load (path-append libdir "siteinit.scm")))
+(if (probe_file (path-append sysconfdir "festival.scm"))
+    (load (path-append sysconfdir "festival.scm")))
 
 ;;;  User initialization, if a user has a personal customization
 ;;;  file loaded it
