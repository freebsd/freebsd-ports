--- ext/fetch/tests.rs	2026-12-09 12:26:58 UTC
+++ ext/fetch/tests.rs
@@ -108,8 +108,16 @@ async fn test_http_proxy_h2_ipv4() {
   run_test_client(prx_addr, src_addr, "http", http::Version::HTTP_2).await;
 }
 
+/// Whether the host has an IPv6 loopback (the kernel may lack INET6).
+fn ipv6_loopback_available() -> bool {
+  std::net::TcpListener::bind((Ipv6Addr::LOCALHOST, 0)).is_ok()
+}
+
 #[tokio::test]
 async fn test_http_proxy_h2_ipv6() {
+  if !ipv6_loopback_available() {
+    return;
+  }
   let src_addr = create_https_server(true, Ipv6Addr::LOCALHOST.into()).await;
   let prx_addr = create_http_proxy(src_addr).await;
   run_test_client(prx_addr, src_addr, "http", http::Version::HTTP_2).await;
@@ -124,6 +132,9 @@ async fn test_https_proxy_h2_ipv6() {
 
 #[tokio::test]
 async fn test_https_proxy_h2_ipv6() {
+  if !ipv6_loopback_available() {
+    return;
+  }
   let src_addr = create_https_server(true, Ipv6Addr::LOCALHOST.into()).await;
   let prx_addr = create_https_proxy(src_addr).await;
   run_test_client(prx_addr, src_addr, "https", http::Version::HTTP_2).await;
@@ -145,6 +156,9 @@ async fn test_socks_proxy_h2_ipv6() {
 
 #[tokio::test]
 async fn test_socks_proxy_h2_ipv6() {
+  if !ipv6_loopback_available() {
+    return;
+  }
   let src_addr = create_https_server(true, Ipv6Addr::LOCALHOST.into()).await;
   let prx_addr = create_socks_proxy(src_addr).await;
   run_test_client(prx_addr, src_addr, "socks5", http::Version::HTTP_2).await;
