Description: Use dataclasses.field(default_factory=...) for the Point/Color
  defaults in cgobuilder, which Python 3.11 rejects.
Issue ID: none
Changeset: none
TODO: Submit upstream; drop once a release includes the fix.

--- modules/pymol/cgobuilder.py.orig	2025-01-25 04:19:47 UTC
+++ modules/pymol/cgobuilder.py
@@ -99,9 +99,9 @@ class Sphere(CGO):
         radius (float): sphere radius
         color (Color): sphere color
     """
-    center: Point = Point(0, 0, 0)
+    center: Point = dataclasses.field(default_factory=lambda: Point(0, 0, 0))
     radius: float = 0.0
-    color: Color = Point(0, 0, 0)
+    color: Color = dataclasses.field(default_factory=lambda: Point(0, 0, 0))
 
     def rebuild(self) -> None:
         """
@@ -127,11 +127,11 @@ class Cylinder(CGO):
         color1 (Color): color of first cylinder half
         color2 (Color): color of second cylinder half
     """
-    point1: Point = Point(0, 0, 0)
-    point2: Point = Point(1, 1, 1)
+    point1: Point = dataclasses.field(default_factory=lambda: Point(0, 0, 0))
+    point2: Point = dataclasses.field(default_factory=lambda: Point(1, 1, 1))
     radius: float = 1.0
-    color1: Color = Point(0, 0, 0)
-    color2: Color = Color(0, 0, 0)
+    color1: Color = dataclasses.field(default_factory=lambda: Point(0, 0, 0))
+    color2: Color = dataclasses.field(default_factory=lambda: Color(0, 0, 0))
 
     def rebuild(self) -> None:
         """
@@ -160,10 +160,10 @@ class Torus(CGO):
         samples (int): number of samples to generate torus segment
         csamples (int): number of samples to generate torus ring
     """
-    center: Point = Point(0.0, 0.0, 0.0)
-    normal: Point = Point(0.0, 0.0, 1.0)
+    center: Point = dataclasses.field(default_factory=lambda: Point(0.0, 0.0, 0.0))
+    normal: Point = dataclasses.field(default_factory=lambda: Point(0.0, 0.0, 1.0))
     radius: float = 1.0
-    color: Color = Color(0.0, 1.0, 1.0, 1.0)
+    color: Color = dataclasses.field(default_factory=lambda: Color(0.0, 1.0, 1.0, 1.0))
     cradius: float = 0.25
     samples: int = 20
     csamples: int = 20
@@ -245,10 +245,10 @@ class Cone(CGO):
         radius (float): cone base radius
         color (Color): cone color
     """
-    tip: Point = Point(1.0, 0.0, 0.0)
-    base_center: Point = Point(0.0, 0.0, 0.0)
+    tip: Point = dataclasses.field(default_factory=lambda: Point(1.0, 0.0, 0.0))
+    base_center: Point = dataclasses.field(default_factory=lambda: Point(0.0, 0.0, 0.0))
     radius: float = 1.0
-    color: Color = Color(0.0, 0.0, 0.0)
+    color: Color = dataclasses.field(default_factory=lambda: Color(0.0, 0.0, 0.0))
 
     def rebuild(self) -> None:
         """
