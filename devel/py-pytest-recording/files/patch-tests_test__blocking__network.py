-- Remove the AF_NETLINK based test.
-- FreeBSD has no AF_NETLINK, so the import of socket.AF_NETLINK in the tests fails.
--- tests/test_blocking_network.py.orig
+++ tests/test_blocking_network.py
@@ -14,11 +14,9 @@
 from pytest_recording import network
 from pytest_recording.network import blocking_context
 
-# Windows doesn’t have AF_NETLINK & AF_UNIX
 try:
-    from socket import AF_NETLINK, AF_UNIX
+    from socket import AF_UNIX
 except ImportError:
-    AF_NETLINK = None  # type: ignore[assignment, misc]
     AF_UNIX = None  # type: ignore[assignment, misc]
 
 
@@ -32,7 +30,6 @@
     pycurl = None  # type: ignore[assignment]
 
 
-skip_netlink = pytest.mark.skipif(AF_NETLINK is None, reason="AF_NETLINK not available on this platform")
 skip_unix = pytest.mark.skipif(AF_UNIX is None, reason="AF_UNIX not available on this platform")
 
 
@@ -179,16 +176,6 @@
     assert str(exc.value) == "Network is disabled for host './blocked_socket' (allowed hosts: './allowed_socket')"
 
 
-# When not AF_UNIX, AF_INET or AF_INET6 socket is used
-# Then socket.socket.connect call is blocked, even if resource name is in the allowed list
-@skip_netlink
-@pytest.mark.block_network(allowed_hosts=["./allowed_socket", "127.0.0.1", "0"])
-def test_blocked():
-    with pytest.raises(RuntimeError) as exc:
-        call((0, 0), AF_NETLINK, SOCK_RAW)
-    assert str(exc.value) == "Network is disabled for host '' (allowed hosts: './allowed_socket', '127.0.0.1', '0')"
-
-
 # When record is disabled
 
 
