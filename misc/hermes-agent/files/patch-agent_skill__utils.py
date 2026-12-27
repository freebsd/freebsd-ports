--- agent/skill_utils.py.orig	2026-12-24 19:30:34 UTC
+++ agent/skill_utils.py
@@ -142,7 +142,8 @@ def skill_matches_platform_list(platforms: Any) -> boo
     for platform in platforms:
         normalized = str(platform).lower().strip()
         mapped = PLATFORM_MAP.get(normalized, normalized)
-        if current.startswith(mapped):
+        # FreeBSD is POSIX-compatible: accept linux-tagged skills too.
+        if current.startswith(mapped) or (sys.platform.startswith("freebsd") and mapped == "linux"):
             return True
     return False
 
