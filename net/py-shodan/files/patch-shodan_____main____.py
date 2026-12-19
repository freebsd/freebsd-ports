Use importlib.metadata for the CLI plugins and "shodan version" instead
of pkg_resources, which needs setuptools at run time and is gone in setuptools 82.
Backport of upstream PR https://github.com/achillean/shodan-python/pull/253
(shodan/__main__.py only).

--- shodan/__main__.py.orig	2023-08-15 17:51:57 UTC
+++ shodan/__main__.py
@@ -30,7 +30,6 @@
 import csv
 import os
 import os.path
-import pkg_resources
 import shodan
 import shodan.helpers as helpers
 import threading
@@ -38,6 +37,11 @@
 import time
 import json
 
+try:
+    from importlib.metadata import entry_points, version as package_version
+except ImportError:
+    from importlib_metadata import entry_points, version as package_version
+
 # The file converters that are used to go from .json.gz to various other formats
 from shodan.cli.converter import CsvConverter, KmlConverter, GeoJsonConverter, ExcelConverter, ImagesConverter
 
@@ -50,7 +54,6 @@
 
 # Allow 3rd-parties to develop custom commands
 from click_plugins import with_plugins
-from pkg_resources import iter_entry_points
 
 # Large subcommands are stored in separate modules
 from shodan.cli.alert import alert
@@ -76,9 +79,16 @@
     basestring = str
 
 
+def iter_plugin_entry_points(group):
+    discovered = entry_points()
+    if isinstance(discovered, dict):
+        return discovered.get(group, ())
+    return discovered.select(group=group)
+
+
 # Define the main entry point for all of our commands
 # and expose a way for 3rd-party plugins to tie into the Shodan CLI.
-@with_plugins(iter_entry_points('shodan.cli.plugins'))
+@with_plugins(iter_plugin_entry_points('shodan.cli.plugins'))
 @click.group(context_settings=CONTEXT_SETTINGS)
 def main():
     pass
@@ -942,7 +952,7 @@
 @main.command()
 def version():
     """Print version of this tool."""
-    print(pkg_resources.get_distribution("shodan").version)
+    print(package_version('shodan'))
 
 
 if __name__ == '__main__':
