-- default cache location to ~/.cache/emscripten
-- see also https://github.com/emscripten-core/emscripten/issues/23284

--- tools/config.py.orig	2026-12-08 19:20:15 UTC
+++ tools/config.py
@@ -29,15 +29,15 @@ NODE_JS = None
 }
 
 NODE_JS = None
-BINARYEN_ROOT = None
-LLVM_ADD_VERSION = None
-CLANG_ADD_VERSION = None
+BINARYEN_ROOT = '/usr/local'
+LLVM_ADD_VERSION = 'devel'
+CLANG_ADD_VERSION = 'devel'
 CLOSURE_COMPILER = None
 FROZEN_CACHE = None
-CACHE = None
+CACHE = f"{os.environ['HOME']}/.cache/emscripten"
 PORTS = None
 COMPILER_WRAPPER = None
-LLVM_ROOT = None
+LLVM_ROOT = '/usr/local/bin'
 
 # Set by init()
 EM_CONFIG = None
