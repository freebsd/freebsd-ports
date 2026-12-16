-- Return a FreeBSD-capable SandboxCapability in tests so the test code
-- compiles on FreeBSD.  Without this, a_usable_capability() has no branch
-- for target_os "freebsd" and returns (), causing a type mismatch.
-- upstreamed: https://github.com/k4yt3x/meka/pull/9

--- crates/meka-base/src/sandbox/tests.rs.orig	2026-12-07 21:21:02 UTC
+++ crates/meka-base/src/sandbox/tests.rs
@@ -492,6 +492,10 @@ fn a_usable_capability() -> super::SandboxCapability {
     {
         super::SandboxCapability::RestrictedToken
     }
+    #[cfg(target_os = "freebsd")]
+    {
+        super::SandboxCapability::Unavailable
+    }
 }
 
 /// The Windows resolution takes the Linux shape: a pin is binding and probes that backend
