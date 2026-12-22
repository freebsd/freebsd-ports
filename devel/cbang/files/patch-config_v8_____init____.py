--- config/v8/__init__.py.orig	2023-03-09 16:36:47 UTC
+++ config/v8/__init__.py
@@ -8,7 +8,7 @@ def configure(conf):
     else: lib_suffix.append('/build/Debug/lib')
 
     if not 'V8_INCLUDE' in os.environ and not 'V8_HOME' in os.environ:
-        os.environ['V8_INCLUDE'] = '/usr/include/v8'
+        os.environ['V8_INCLUDE'] = '/usr/local/include'
 
     conf.CBCheckHome('v8', lib_suffix = lib_suffix)
 
@@ -16,6 +16,10 @@ def configure(conf):
         conf.CBRequireLib('winmm')
         conf.CBCheckLib('dbghelp')
 
+    # V8 >= 15.4 refuses to compile unless the embedder defines this
+    conf.env.AppendUnique(CPPDEFINES = ['V8_CPPGC_MICROTASK_QUEUE=1'])
+    conf.env.CBConfigDef('V8_CPPGC_MICROTASK_QUEUE=1')
+
     conf.CBRequireCXXHeader('v8.h')
     conf.CBRequireCXXHeader('libplatform/libplatform.h')
 
@@ -29,8 +33,10 @@ def configure(conf):
                 conf.CBRequireLib('v8_base.x64')
             else: conf.CBRequireLib('v8_base.ia32')
 
-    if conf.env.get('v8_compress_pointers'):
-        conf.env.CBConfigDef('V8_COMPRESS_POINTERS')
+    # v8config.h of lang/v8 includes v8-gn.h, which defines the configuration
+    # libv8 was built with (pointer compression, sandbox and others); a
+    # mismatch makes v8::V8::Initialize() abort, and the empty definition
+    # here breaks the checks of v8-gn.h.
 
     conf.env.CBConfigDef('HAVE_V8')
 
