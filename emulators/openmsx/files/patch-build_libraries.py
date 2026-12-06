--- build/libraries.py.orig	2026-10-28 09:35:11 UTC
+++ build/libraries.py
@@ -149,8 +149,23 @@ class ALSA(Library):
 		return True
 
 	@classmethod
+	def getCompileFlags(cls, platform, linkStatic, distroRoot):
+		if platform in ('freebsd', 'dragonfly'):
+			# alsa-lib is in ports. Like for GL, the ports directory isn't
+			# added for a system library and the system compiler doesn't
+			# search it by itself; -idirafter keeps it from overriding the
+			# headers of the 3rd party libraries in the staticbindist.
+			return '-idirafter %s/include' % environ.get('LOCALBASE', '/usr/local')
+		else:
+			return super().getCompileFlags(platform, linkStatic, distroRoot)
+
+	@classmethod
 	def getLinkFlags(cls, platform, linkStatic, distroRoot):
-		flags = super().getLinkFlags(platform, linkStatic, distroRoot)
+		if platform in ('freebsd', 'dragonfly'):
+			# see getCompileFlags()
+			flags = '-L%s/lib -lasound' % environ.get('LOCALBASE', '/usr/local')
+		else:
+			flags = super().getLinkFlags(platform, linkStatic, distroRoot)
 		if linkStatic:
 			flags += ' -lpthread'
 		return flags
@@ -198,8 +213,10 @@ class GL(Library):
 
 	@classmethod
 	def isSystemLibrary(cls, platform):
-		# On *BSD, OpenGL is in ports, not in the base system.
-		return not platform.endswith('bsd')
+		# On *BSD, OpenGL is in ports, not in the base system. But we can't
+		# build it ourselves, and a system that runs openMSX has it installed
+		# anyway (just like X11, which is in ports as well).
+		return True
 
 	@classmethod
 	def getHeaders(cls, platform):
@@ -212,6 +229,15 @@ class GL(Library):
 	def getCompileFlags(cls, platform, linkStatic, distroRoot):
 		if platform in ('netbsd', 'openbsd'):
 			return '-isystem /usr/X11R6/include -isystem /usr/X11R7/include'
+		elif platform in ('freebsd', 'dragonfly'):
+			# Mesa is in ports. As a system library, GL doesn't get the ports
+			# directory from the base class (and for the staticbindist that
+			# directory is the 3rd party install directory), so add it here.
+			# Not every compiler searches it by itself: GCC from ports does,
+			# the system compiler (Clang) doesn't. With -idirafter it's
+			# searched last, so it doesn't override other headers (e.g. those
+			# of the 3rd party libraries in the staticbindist).
+			return '-idirafter %s/include' % environ.get('LOCALBASE', '/usr/local')
 		else:
 			return super().getCompileFlags(
 				platform, linkStatic, distroRoot
@@ -225,6 +251,9 @@ class GL(Library):
 			return '-lopengl32'
 		elif platform in ('netbsd', 'openbsd'):
 			return '-L/usr/X11R6/lib -L/usr/X11R7/lib -lGL'
+		elif platform in ('freebsd', 'dragonfly'):
+			# see getCompileFlags()
+			return '-L%s/lib -lGL' % environ.get('LOCALBASE', '/usr/local')
 		else:
 			return super().getLinkFlags(platform, linkStatic, distroRoot)
 
