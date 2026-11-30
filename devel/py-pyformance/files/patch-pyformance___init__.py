Description: Drop the pkg_resources namespace declaration.  setup.py
  declares no namespace packages and nothing else installs into
  pyformance/, so the line only pulled in setuptools at run time.
Issue ID: none
Changeset: none
TODO: Upstream is dead (no commits since 2018-12); keep locally.

--- pyformance/__init__.py.orig	2017-10-08 11:44:59 UTC
+++ pyformance/__init__.py
@@ -1,6 +1,4 @@
-__import__('pkg_resources').declare_namespace(__name__)
-
 from .registry import MetricsRegistry, global_registry, set_global_registry
 from .registry import timer, counter, meter, histogram, gauge
 from .registry import dump_metrics, clear, count_calls, meter_calls, hist_calls, time_calls
 from .meters.timer import call_too_long
