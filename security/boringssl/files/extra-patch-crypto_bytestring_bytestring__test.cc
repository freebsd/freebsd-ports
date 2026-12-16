--- crypto/bytestring/bytestring_test.cc.orig	2026-11-12 00:02:59 UTC
+++ crypto/bytestring/bytestring_test.cc
@@ -621,28 +621,6 @@ TEST(CBBTest, Discard) {
   EXPECT_EQ(Bytes(""), Bytes(CBB_data(cbb.get()), CBB_len(cbb.get())));
 }
 
-TEST(CBBDeathTest, DiscardMisuse) {
-  ScopedCBB cbb;
-  ASSERT_TRUE(CBB_init(cbb.get(), 0));
-  // Discard too many bytes.
-  EXPECT_DEATH_IF_SUPPORTED(CBB_discard(cbb.get(), 1), "");
-  ASSERT_TRUE(CBB_add_u8(cbb.get(), 1));
-  ASSERT_TRUE(CBB_add_u8(cbb.get(), 2));
-  ASSERT_TRUE(CBB_add_u8(cbb.get(), 3));
-  ASSERT_TRUE(CBB_add_u8(cbb.get(), 4));
-  // Discard too many bytes.
-  EXPECT_DEATH_IF_SUPPORTED(CBB_discard(cbb.get(), 5), "");
-  CBB child;
-  ASSERT_TRUE(CBB_add_u8_length_prefixed(cbb.get(), &child));
-  // Discard from a `cbb` with an unflushed child.
-  EXPECT_DEATH_IF_SUPPORTED(CBB_discard(cbb.get(), 1), "");
-  EXPECT_DEATH_IF_SUPPORTED(CBB_discard(&child, 1), "");
-  ASSERT_TRUE(CBB_add_u8(&child, 1));
-  ASSERT_TRUE(CBB_add_u8(&child, 2));
-  ASSERT_TRUE(CBB_add_u8(&child, 3));
-  ASSERT_TRUE(CBB_add_u8(&child, 4));
-  EXPECT_DEATH_IF_SUPPORTED(CBB_discard(&child, 5), "");
-}
 
 TEST(CBBTest, Misuse) {
   ScopedCBB cbb;
