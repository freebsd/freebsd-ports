Description: Parse multipart headers with email.message.Message instead of
  cgi.parse_header (cgi was removed in Python 3.13).
Issue ID: none
Changeset: none
TODO: Upstream is dead (last release 1.2 in 2018); keep locally.

--- couchdb/multipart.py.orig	2016-02-03 20:35:15 UTC
+++ couchdb/multipart.py
@@ -9,7 +9,6 @@
 """Support for streamed reading and writing of multipart MIME content."""
 
 from base64 import b64encode
-from cgi import parse_header
 from email import header
 
 try:
@@ -20,6 +19,13 @@ except ImportError:
 import uuid
 
 from couchdb import util
+from email.message import Message
+
+
+def parse_header(line):
+    msg = Message()
+    msg['content-type'] = line
+    return msg.get_content_type(), dict(msg.get_params()[1:])
 
 __all__ = ['read_multipart', 'write_multipart']
 __docformat__ = 'restructuredtext en'
