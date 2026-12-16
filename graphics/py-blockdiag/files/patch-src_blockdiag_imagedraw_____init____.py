Load the image drawer entry points with importlib.metadata instead of
pkg_resources, which needs setuptools at run time and is gone in
setuptools 82.
Upstream issue: https://github.com/blockdiag/blockdiag/issues/186

--- src/blockdiag/imagedraw/__init__.py.orig	2021-12-06 16:43:47 UTC
+++ src/blockdiag/imagedraw/__init__.py
@@ -13,7 +13,7 @@
 #  See the License for the specific language governing permissions and
 #  limitations under the License.
 
-import pkg_resources
+from importlib.metadata import entry_points
 
 from blockdiag.utils.logging import warning
 
@@ -21,14 +21,14 @@ def init_imagedrawers(debug=False):
 
 
 def init_imagedrawers(debug=False):
-    for drawer in pkg_resources.iter_entry_points('blockdiag_imagedrawers'):
+    for drawer in entry_points(group='blockdiag_imagedrawers'):
         try:
             module = drawer.load()
             if hasattr(module, 'setup'):
                 module.setup(module)
         except Exception as exc:
             if debug:
-                warning('Failed to load %s: %r' % (drawer.module_name, exc))
+                warning('Failed to load %s: %r' % (drawer.module, exc))
 
 
 def install_imagedrawer(ext, drawer):
