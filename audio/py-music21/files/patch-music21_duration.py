-- Fix a test failure caused by a doctest in duration.py leaving the global
-- humdrum.spineParser.flavors['JRP'] flag set to True, which changes the
-- interpretation of dotted tuplets in subsequent humdrum tests.
-- Save and restore the flag around the doctest that enables it.
-- Reported upstream: https://github.com/cuthbertLab/music21/issues/XXXX
--- music21/duration.py.orig	2026-12-23 15:31:38 UTC
+++ music21/duration.py
@@ -3411,6 +3411,7 @@ class TupletFixer:
         There is a side format of humdrum that the Josquin Research Project uses
         for long notes like the 3%2.
 
+        >>> saved_jrp = humdrum.spineParser.flavors['JRP']
         >>> humdrum.spineParser.flavors['JRP'] = True
 
         Since Humdrum parsing is going to apply TupletFixer, we will temporarily
@@ -3434,6 +3435,7 @@ class TupletFixer:
         {10.6667 - 12.0} <music21.note.Note F#>
 
         >>> duration.TupletFixer.fixBrokenTupletDuration = saved_fixed_broken
+        >>> humdrum.spineParser.flavors['JRP'] = saved_jrp
         >>> tf = duration.TupletFixer(m1)
         >>> tupletGroups = tf.findTupletGroups(incorporateGroupings=True)
         >>> tupletGroups
