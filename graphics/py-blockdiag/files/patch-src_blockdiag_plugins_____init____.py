Look up plugin entry points with importlib.metadata instead of
pkg_resources, which needs setuptools at run time and is gone in
setuptools 82.
Upstream issue: https://github.com/blockdiag/blockdiag/issues/186

--- src/blockdiag/plugins/__init__.py.orig	2021-12-06 16:43:47 UTC
+++ src/blockdiag/plugins/__init__.py
@@ -13,7 +13,7 @@
 #  See the License for the specific language governing permissions and
 #  limitations under the License.
 
-from pkg_resources import iter_entry_points
+from importlib.metadata import entry_points
 
 from blockdiag.utils.logging import warning
 
@@ -28,7 +28,7 @@ def load(plugins, diagram, **kwargs):
             warning('plugin "%s" is already loaded. ignored.', name)
             return
 
-        for ep in iter_entry_points('blockdiag_plugins', name):
+        for ep in entry_points(group='blockdiag_plugins', name=name):
             module = ep.load()
             loaded_plugins.append(name)
             if hasattr(module, 'setup'):
