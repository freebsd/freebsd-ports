matplotlib 3.9 removed matplotlib.cm.get_cmap, and current matplotlib names a
ListedColormap "unnamed", so draw_legend() and make_col_list() fail.

Obtained from:	https://github.com/earthlab/earthpy/commit/fed460fdece2 (plot.py)
		https://github.com/earthlab/earthpy/commit/c557a13200d6 (plot.py)

--- earthpy/plot.py.orig	2026-10-02 18:34:27 UTC
+++ earthpy/plot.py
@@ -10,7 +10,6 @@ from matplotlib import patches as mpatches
 import numpy.ma as ma
 import matplotlib.pyplot as plt
 from matplotlib import patches as mpatches
-from matplotlib.colors import ListedColormap
 from mpl_toolkits.axes_grid1 import make_axes_locatable
 from skimage import exposure
 import earthpy.spatial as es
@@ -646,7 +645,7 @@ def make_col_list(unique_vals, nclasses=None, cmap=Non
     col_index.append(1.0)
 
     # Create cmap list of colors
-    cm = plt.cm.get_cmap(cmap)
+    cm = plt.get_cmap(cmap) if isinstance(cmap, (str, type(None))) else cmap
 
     return [cm(c) for c in col_index]
 
@@ -706,12 +705,7 @@ def draw_legend(im_ax, bbox=(1.05, 1), titles=None, cm
     # If classes not provided, get them from the im array in the ax object
     # Else use provided vals
     if classes is not None:
-        # Get the colormap from the mpl object
-        cmap = im_ax.cmap.name
-
-        # If the colormap is manually generated from a list
-        if cmap == "from_list":
-            cmap = ListedColormap(im_ax.cmap.colors)
+        cmap = im_ax.cmap
 
         colors = make_col_list(
             nclasses=len(classes), unique_vals=classes, cmap=cmap
