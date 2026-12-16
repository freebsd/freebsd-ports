Description: Re-raise the exception passed to start_response() as exc_info itself,
  as PEP 3333 advises, instead of constructing a new one from its class
  with the instance as the only argument, which raised TypeError for
  exceptions whose constructor takes other arguments (e.g.
  UnicodeDecodeError) and hid the original error.
Issue ID: none
Changeset: https://git.subdivi.de/~helmut/wsgitools.git/commit/?id=253347e6177fa86bad32dd919f1768e5c2d6f96c
TODO: Drop when updating to a release after 0.3.1.

--- wsgitools/scgi/forkpool.py.orig	2020-03-09 16:20:38 UTC
+++ wsgitools/scgi/forkpool.py
@@ -21,7 +21,7 @@ from wsgitools.scgi import _convert_envi
 
 if sys.version_info[0] >= 3:
     def exc_info_for_raise(exc_info):
-        return exc_info[0](exc_info[1]).with_traceback(exc_info[2])
+        return exc_info[1].with_traceback(exc_info[2])
 else:
     def exc_info_for_raise(exc_info):
         return exc_info[0], exc_info[1], exc_info[2]
