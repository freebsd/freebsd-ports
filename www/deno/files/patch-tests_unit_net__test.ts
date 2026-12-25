--- tests/unit/net_test.ts	2026-12-09 19:44:53 UTC
+++ tests/unit/net_test.ts
@@ -42,7 +42,11 @@ Deno.test(
     assertEquals(listener.addr.hostname, "127.0.0.1");
     // Ephemeral port range starts at 49152 according to RFC 6335 / IANA, but
     // many OSes use the lower number below (old OSes also started at 1024)
-    assertGreaterOrEqual(listener.addr.port, 32768);
+    // and FreeBSD (net.inet.ip.portrange.first) 10000
+    assertGreaterOrEqual(
+      listener.addr.port,
+      Deno.build.os === "freebsd" ? 10000 : 32768,
+    );
     listener.close();
   },
 );
@@ -77,7 +81,10 @@ Deno.test(
     assertEquals(socket.addr.hostname, "127.0.0.1");
     // Ephemeral port range starts at 49152 according to RFC 6335 / IANA, but
     // many OSes use the lower number below (old OSes also started at 1024)
-    assertGreaterOrEqual(socket.addr.port, 32768);
+    assertGreaterOrEqual(
+      socket.addr.port,
+      Deno.build.os === "freebsd" ? 10000 : 32768,
+    );
     socket.close();
   },
 );
