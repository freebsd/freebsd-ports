--- python/tvm/libinfo.py.orig	2026-11-18 18:39:45 UTC
+++ python/tvm/libinfo.py
@@ -52,6 +52,7 @@ def package_lib_paths() -> list[Path]:
         pkg / "lib",  # wheel layout
         _dev_top_directory() / "build" / "lib",  # dev: <worktree>/build/lib
         _dev_top_directory() / "lib",  # dev: <worktree>/lib
+        Path("%%LOCALBASE%%/lib"),  # FreeBSD: libraries from misc/tvm
     ]
     return paths

@@ -83,6 +84,7 @@ def find_include_path() -> str:
         paths=[
             _rel_top_directory() / "include",
             _dev_top_directory() / "include",
+            Path("%%LOCALBASE%%/include"),  # FreeBSD: headers from misc/tvm
         ],
         cond=lambda p: (p / "tvm" / "runtime").is_dir(),
     ):
