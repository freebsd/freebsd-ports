--- src/Compiler/Scheme/Chez.idr.orig	2025-10-31 21:20:37 UTC
+++ src/Compiler/Scheme/Chez.idr
@@ -97,6 +97,9 @@ schHeader chez libs whole
       [(i3le ti3le a6le ta6le tarm64le)
          (with-exception-handler (lambda(x) (load-shared-object "libc.so"))
             (lambda () (load-shared-object "libc.so.6")))]
+      [(tarm64fb tpb64l tpb64b)
+         (with-exception-handler (lambda(x) (load-shared-object "libc.so"))
+            (lambda () (load-shared-object "libc.so.7")))]
       [(i3osx ti3osx a6osx ta6osx tarm64osx tppc32osx tppc64osx) (load-shared-object "libc.dylib")]
       [(i3nt ti3nt a6nt ta6nt) (load-shared-object "msvcrt.dll")]
       [else (load-shared-object "libc.so")])
