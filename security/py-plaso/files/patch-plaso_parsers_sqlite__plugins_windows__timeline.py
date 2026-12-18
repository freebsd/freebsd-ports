--- plaso/parsers/sqlite_plugins/windows_timeline.py.orig	2026-10-27 08:18:11 UTC
+++ plaso/parsers/sqlite_plugins/windows_timeline.py
@@ -87,15 +87,15 @@ class WindowsTimelinePlugin(interface.SQLitePlugin):
             (
                 "SELECT StartTime, Payload, PackageName FROM Activity "
                 "INNER JOIN Activity_PackageId ON Activity.Id = "
-                'Activity_PackageId.ActivityId WHERE instr(Payload, "UserEngaged") > 0'
-                ' AND Platform = "packageid"'
+                'Activity_PackageId.ActivityId WHERE instr(Payload, \'UserEngaged\') > 0'
+                ' AND Platform = \'packageid\''
             ),
             "ParseUserEngagedRow",
         ),
         (
             (
                 "SELECT StartTime, Payload, AppId FROM Activity "
-                'WHERE instr(Payload, "UserEngaged") = 0'
+                'WHERE instr(Payload, \'UserEngaged\') = 0'
             ),
             "ParseGenericRow",
         ),
