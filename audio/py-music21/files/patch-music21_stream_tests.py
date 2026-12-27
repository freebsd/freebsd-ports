-- Skip external-viewer tests in TestExternal that call Lilypond and other
-- GUI/printing tools; these are meant for interactive use and fail in a
-- headless package build because the installed Lilypond currently errors
-- out with a Guile %export problem.
--- music21/stream/tests.py.orig	2026-12-23 15:33:26 UTC
+++ music21/stream/tests.py
@@ -65,7 +65,9 @@ class TestExternal(unittest.TestCase):
 
 # ------------------------------------------------------------------------------
 class TestExternal(unittest.TestCase):
-    show = True
+    # Skip tests that call external viewers (Lilypond, MuseScore, etc.)
+    # in headless/package builds; they are meant for interactive use.
+    show = False
 
     def testLilySimple(self):
         a = Stream()
