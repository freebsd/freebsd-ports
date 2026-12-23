Honor FreeBSD's hier(7) layout for the system-wide configuration directory.

Upstream falls back to /etc/opencode on every platform that is neither Darwin
nor Windows.  FreeBSD ports install into LOCALBASE, so use
/usr/local/etc/opencode there instead, alongside the rest of the package's
configuration.

Upstream PR: https://github.com/anomalyco/opencode/pull/58347

--- packages/core/src/config/discovery.ts.orig	2026-12-20 06:36:25 UTC
+++ packages/core/src/config/discovery.ts
@@ -37,6 +37,7 @@ export function systemDirectory(
   // and managed policy must not follow it.
   if (platform === "win32")
     return AbsolutePath.make(path.win32.join(path.win32.parse(windowsDirectory()).root, "ProgramData", "opencode"))
+  if (platform === "freebsd") return AbsolutePath.make("/usr/local/etc/opencode")
   return AbsolutePath.make("/etc/opencode")
 }
 
