--- test/gtest/ucp/test_ucp_proto_mock.cc.orig	2026-12-07 13:27:04 UTC
+++ test/gtest/ucp/test_ucp_proto_mock.cc
@@ -1601,6 +1601,7 @@ UCP_INSTANTIATE_TEST_CASE_TLS(test_ucp_proto_mock_fall
 
 UCP_INSTANTIATE_TEST_CASE_TLS(test_ucp_proto_mock_fallback, mm_cma,
                               "posix,cma")
+#endif
 
 class test_ucp_proto_mock_tcp : public test_ucp_proto_mock {
 public:
