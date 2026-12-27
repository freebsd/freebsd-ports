--- net/socket/udp_socket_unittest.cc.orig	2026-12-22 13:31:19 UTC
+++ net/socket/udp_socket_unittest.cc
@@ -2617,7 +2617,7 @@ TEST_F(UDPSocketTest, SSMSourceFilteringMultiNICIPv6) 
 // InternalRecvFrom).
 #if BUILDFLAG(IS_POSIX) || BUILDFLAG(IS_FUCHSIA)
 TEST_F(UDPSocketTest, ReadMultiple) {
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
   base::MetricsSubSampler::ScopedAlwaysSampleForTesting scoped_always_sample;
   base::HistogramTester histogram_tester;
 #endif
@@ -2708,7 +2708,7 @@ TEST_F(UDPSocketTest, ReadMultiple) {
     auto packet_span = read_buf->span().subspan(actual.offset, actual.length);
     EXPECT_EQ(base::as_string_view(packet_span), expected.data);
   }
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
   histogram_tester.ExpectUniqueSample("Net.UDPSocketPosix.RecvMmsgPacketsRead",
                                       packets.size(), 1);
 #endif
@@ -2723,7 +2723,7 @@ TEST_F(UDPSocketTest, ReadMultiple) {
 // platforms. Consequently, the read operation succeeds instead of failing, and
 // we cannot test the control message truncation behavior on fallback platforms
 // without modifying the general-purpose RecvFrom implementation.
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
 TEST_F(UDPSocketTest, ReadMultipleControlTruncated) {
   base::MetricsSubSampler::ScopedAlwaysSampleForTesting scoped_always_sample;
   base::HistogramTester histogram_tester;
@@ -2790,7 +2790,7 @@ TEST_F(UDPSocketTest, ReadMultipleControlTruncated) {
         // BUILDFLAG(IS_ANDROID)
 
 TEST_F(UDPSocketTest, ReadMultiple_TooBig) {
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
   base::MetricsSubSampler::ScopedAlwaysSampleForTesting scoped_always_sample;
   base::HistogramTester histogram_tester;
 #endif
@@ -2834,14 +2834,14 @@ TEST_F(UDPSocketTest, ReadMultiple_TooBig) {
 
   ASSERT_FALSE(read_result.has_value());
   EXPECT_EQ(read_result.error(), ERR_MSG_TOO_BIG);
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
   histogram_tester.ExpectTotalCount("Net.UDPSocketPosix.RecvMmsgPacketsRead",
                                     0);
 #endif
 }
 
 TEST_F(UDPSocketTest, ReadMultiple_Async) {
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
   base::MetricsSubSampler::ScopedAlwaysSampleForTesting scoped_always_sample;
   base::HistogramTester histogram_tester;
 #endif
@@ -2899,7 +2899,7 @@ TEST_F(UDPSocketTest, ReadMultiple_Async) {
   auto packet_span = read_buf->span().subspan(read_result.value()[0].offset,
                                               read_result.value()[0].length);
   EXPECT_EQ(base::as_string_view(packet_span), packet);
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
   histogram_tester.ExpectUniqueSample("Net.UDPSocketPosix.RecvMmsgPacketsRead",
                                       1, 1);
 #endif
@@ -2936,7 +2936,7 @@ TEST_F(UDPSocketTest, ReadFailsWhenGroEnabled) {
       receiver.Read(read_buf.get(), read_buf->size(), callback.callback()));
 }
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
 class UDPSocketGroTest : public UDPSocketTest {
  protected:
   UDPSocketGroTest()
