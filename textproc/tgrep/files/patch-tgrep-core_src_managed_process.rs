--- tgrep-core/src/managed/process.rs.orig	2026-12-14 18:04:05 UTC
+++ tgrep-core/src/managed/process.rs
@@ -366,7 +366,7 @@ impl OwnedChild {
             if unsafe {
                 libc::waitid(
                     libc::P_PID,
-                    child.id(),
+                    child.id().into(),
                     &mut info,
                     libc::WEXITED | libc::WNOHANG | libc::WNOWAIT,
                 )
