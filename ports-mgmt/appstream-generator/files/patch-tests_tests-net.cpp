--- tests/tests-net.cpp.orig	2026-12-20 17:51:37 UTC
+++ tests/tests-net.cpp
@@ -46,7 +46,7 @@ class MockHttpServer (public)
 
         sockaddr_in addr{};
         addr.sin_family = AF_INET;
-        addr.sin_addr.s_addr = ::htonl(INADDR_LOOPBACK);
+        addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
         addr.sin_port = 0; // let the kernel pick a free port for us
 
         REQUIRE(::bind(m_listenFd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) == 0);
@@ -54,7 +54,7 @@ class MockHttpServer (public)
 
         socklen_t addrLen = sizeof(addr);
         REQUIRE(::getsockname(m_listenFd, reinterpret_cast<sockaddr *>(&addr), &addrLen) == 0);
-        m_port = ::ntohs(addr.sin_port);
+        m_port = ntohs(addr.sin_port);
 
         m_thread = std::thread([this] {
             serve();
