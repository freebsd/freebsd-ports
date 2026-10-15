--- track/test_Road_Segment.cc.orig	2007-06-09 02:00:48 UTC
+++ track/test_Road_Segment.cc
@@ -10,8 +10,7 @@ using namespace std;
 using namespace Vamos_Track;
 using namespace std;
 
-namespace Straight
-{
+BOOST_AUTO_TEST_SUITE (Straight)
   struct Straight_Fixture
   {
     Straight_Fixture () 
@@ -66,10 +65,9 @@ namespace Straight
     BOOST_CHECK_CLOSE (track_pos.x, f.segment.length () + 1, 1e-6);
     BOOST_CHECK_CLOSE (track_pos.y, 1.0, 1e-6);
   }
-}
+BOOST_AUTO_TEST_SUITE_END ()
 
-namespace Moved_Straight
-{
+BOOST_AUTO_TEST_SUITE (Moved_Straight)
   struct Moved_Straight_Fixture : public Straight::Straight_Fixture
   {
     Moved_Straight_Fixture ()
@@ -108,10 +106,9 @@ namespace Moved_Straight
     BOOST_CHECK_CLOSE (world_pos.x, -99.0, 1e-6);
     BOOST_CHECK_CLOSE (world_pos.y, 102.0, 1e-6);
   }
-}
+BOOST_AUTO_TEST_SUITE_END ()
 
-namespace Left_Turn 
-{
+BOOST_AUTO_TEST_SUITE (Left_Turn)
   struct Left_Turn_Fixture
   {
     Left_Turn_Fixture ()
@@ -263,10 +260,9 @@ namespace Left_Turn 
     BOOST_CHECK_CLOSE (world_pos.x, r, 1e-6);
     BOOST_CHECK_CLOSE (world_pos.y, r + 2.0, 1e-6);
   }
-}
+BOOST_AUTO_TEST_SUITE_END ()
 
-namespace Right_Turn
-{
+BOOST_AUTO_TEST_SUITE (Right_Turn)
   struct Right_Turn_Fixture
   {
     Right_Turn_Fixture ()
@@ -325,10 +321,9 @@ namespace Right_Turn
     BOOST_CHECK_CLOSE (track_pos.x, 50 * pi, 1e-6);
     BOOST_CHECK_SMALL (track_pos.y, 1e-6);
   }
-}
+BOOST_AUTO_TEST_SUITE_END ()
 
-namespace Skewed
-{
+BOOST_AUTO_TEST_SUITE (Skewed)
   struct Skewed_Fixture
   {
     Skewed_Fixture ()
@@ -396,10 +391,9 @@ namespace Skewed
     BOOST_CHECK_CLOSE (track_pos.x, 100.0, 1e-6);
     BOOST_CHECK_CLOSE (track_pos.y, -10.0, 1e-6);
   }
-}
+BOOST_AUTO_TEST_SUITE_END ()
 
-namespace Skewed_Left_Turn
-{
+BOOST_AUTO_TEST_SUITE (Skewed_Left_Turn)
   struct Skewed_Left_Turn_Fixture
   {
     Skewed_Left_Turn_Fixture ()
@@ -488,10 +482,9 @@ namespace Skewed_Left_Turn
     BOOST_CHECK_CLOSE (track_pos.x, 50.0 * pi, 1e-6);
     BOOST_CHECK_CLOSE (track_pos.y, -10.0, 1e-6);
   }
-}
+BOOST_AUTO_TEST_SUITE_END ()
 
-namespace Skewed_Right_Turn
-{
+BOOST_AUTO_TEST_SUITE (Skewed_Right_Turn)
   struct Skewed_Right_Turn_Fixture
   {
     Skewed_Right_Turn_Fixture ()
@@ -580,4 +573,4 @@ namespace Skewed_Right_Turn
     BOOST_CHECK_CLOSE (track_pos.x, 50.0 * pi, 1e-6);
     BOOST_CHECK_CLOSE (track_pos.y, -10.0, 1e-6);
   }
-}
+BOOST_AUTO_TEST_SUITE_END ()
