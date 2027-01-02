--- test/IECore/VectorData.py.orig	2026-12-04 12:10:59 UTC
+++ test/IECore/VectorData.py
@@ -1300,8 +1300,12 @@
 		secondTime = t.stop()
 
 		self.assertNotEqual( h, hm )
-		# should be slow this time, as the hash is being recomputed
-		self.assertGreaterEqual( secondTime, 0.7 * firstTime )
+		# should be slow this time, as the hash is being recomputed. Note the
+		# generous margin : IECore.Timer measures user CPU time, whose resolution
+		# is 1/64s on FreeBSD, so a ~60ms hash is only a handful of ticks. A
+		# recomputed hash is still 3 orders of magnitude slower than a cached one,
+		# which is what this is really distinguishing.
+		self.assertGreaterEqual( secondTime, 0.25 * firstTime )
 
 		t = IECore.Timer()
 		h2 = d2.hash()
@@ -1317,8 +1321,9 @@
 		secondTime = t.stop()
 
 		self.assertEqual( hm, hm2 )
-		# should be slow this time, as the hash is being recomputed
-		self.assertGreaterEqual( secondTime, 0.8 * firstTime )
+		# should be slow this time, as the hash is being recomputed ( see above
+		# for why the margin is so generous )
+		self.assertGreaterEqual( secondTime, 0.25 * firstTime )
 
 class TestInternedStringVectorData( unittest.TestCase ) :
 
