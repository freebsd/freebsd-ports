--- hermes_cli/config_defaults.py.orig	2026-12-13 20:25:58 UTC
+++ hermes_cli/config_defaults.py
@@ -4,6 +4,7 @@ docs of config.yaml.
 docs of config.yaml.
 """
 
+import sys
 from typing import Any
 from hermes_cli.config_defaults_auxiliary import _aux
 from hermes_cli.config_defaults_voice import VOICE_DEFAULTS
@@ -1735,8 +1736,10 @@ DEFAULT_CONFIG: dict[str, Any] = {
         "acked_advisories": [],
         # Lazy-install opt-in backend packages from PyPI when a backend that needs them is first
         # enabled (e.g. `elevenlabs`). False = require explicit pip install for everything beyond
-        # the base set (restricted/audited/air-gapped environments).
-        "allow_lazy_installs": True,
+        # the base set (restricted/audited/air-gapped environments). Defaults to False on FreeBSD:
+        # the package manager owns the site-packages tree, and runtime pip writes there create
+        # pkg-invisible files.
+        "allow_lazy_installs": not sys.platform.startswith("freebsd"),
     },
 
     "cron": {
