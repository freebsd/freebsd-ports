Description: Encode the cgitb HTML page in TracebackMiddleware, which returned
  str instead of bytes, and re-raise the exception passed to
  start_response() as exc_info itself, as PEP 3333 advises, instead of
  constructing a new one from its class with the instance as the only
  argument, which raised TypeError for exceptions whose constructor takes
  other arguments (e.g. UnicodeDecodeError) and hid the original error.
Issue ID: none
Changeset: https://git.subdivi.de/~helmut/wsgitools.git/commit/?id=b12055c53b09eababd1fa7260ecbe4e2e26425e9
  (upstream returns [str2bytes(data)]; this variant also gives the byte
  Content-length)
  https://git.subdivi.de/~helmut/wsgitools.git/commit/?id=253347e6177fa86bad32dd919f1768e5c2d6f96c
TODO: Drop when updating to a release after 0.3.1.

--- wsgitools/middlewares.py.orig	2020-03-09 16:20:38 UTC
+++ wsgitools/middlewares.py
@@ -11,7 +11,7 @@ from wsgitools.internal import bytes2str
 
 if sys.version_info[0] >= 3:
     def exc_info_for_raise(exc_info):
-        return exc_info[0](exc_info[1]).with_traceback(exc_info[2])
+        return exc_info[1].with_traceback(exc_info[2])
 else:
     def exc_info_for_raise(exc_info):
         return exc_info[0], exc_info[1], exc_info[2]
@@ -409,7 +409,7 @@ class TracebackMiddleware(object):
             return CloseableIterator(getattr(ret, "close", None), [first], ret)
         except:
             exc_info = sys.exc_info()
-            data = cgitb.html(exc_info)
+            data = cgitb.html(exc_info).encode()
             start_response("200 OK", [("Content-type", "text/html"),
                                       ("Content-length", str(len(data)))])
             if environ["REQUEST_METHOD"].upper() == "HEAD":
