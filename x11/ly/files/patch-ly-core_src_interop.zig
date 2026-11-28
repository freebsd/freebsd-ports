--- ly-core/src/interop.zig.orig	2026-10-04 07:14:50 UTC
+++ ly-core/src/interop.zig
@@ -260,15 +260,11 @@ fn PlatformStruct() type {
             }
 
             pub fn shutdownSystemImpl() !void {
-                if (isError(unistd.reboot(reboot.RB_POWEROFF))) {
-                    return error.CouldntShutdown;
-                }
+                try std.posix.kill(1, .USR2);
             }
 
             pub fn rebootSystemImpl() !void {
-                if (isError(unistd.reboot(reboot.RB_AUTOBOOT))) {
-                    return error.CouldntReboot;
-                }
+                try std.posix.kill(1, .INT);
             }
         },
         else => @compileError("Unsupported target: " ++ builtin.os.tag),
