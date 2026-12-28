--- agent/skill_utils.py.orig	2026-12-28 01:27:24 UTC
+++ agent/skill_utils.py
@@ -189,7 +189,8 @@ def skill_matches_platform_list(platforms: Any) -> boo
     for platform in platforms:
         normalized = str(platform).lower().strip()
         mapped = PLATFORM_MAP.get(normalized, normalized)
-        if current.startswith(mapped):
+        # FreeBSD is POSIX-compatible: accept linux-tagged skills too.
+        if current.startswith(mapped) or (sys.platform.startswith("freebsd") and mapped == "linux"):
             return True
     return False
 
