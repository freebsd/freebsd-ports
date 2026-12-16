Description: Replace locale.resetlocale(), removed in Python 3.13, with
  setlocale(_LOCALE_, ''), restoring the same category that parse()
  changed (LC_CTYPE on Python 3).  Format the ParseError with the
  exception itself instead of e.message (Python 2 only), which raised
  AttributeError and hid the parse error.
Issue ID: https://github.com/FirebirdSQL/fdb/pull/125
Changeset: none (fdb 2.0.4 log.py still calls resetlocale)
TODO: Submit upstream; drop once a release includes the fix.

--- fdb/log.py.orig	2020-02-01 19:00:00 UTC
+++ fdb/log.py
@@ -23,7 +23,7 @@
 from fdb import ParseError
 from datetime import datetime
 from collections import namedtuple
-from locale import LC_ALL, LC_CTYPE, getlocale, setlocale, resetlocale
+from locale import LC_ALL, LC_CTYPE, getlocale, setlocale
 import sys
 
 LogEntry = namedtuple('LogEntry', 'source_id,timestamp,message')
@@ -76,12 +76,12 @@ def parse(lines):
         if entry_lines:
             yield LogEntry(source_id=source_id, timestamp=timestamp, message='\n'.join(entry_lines))
     except Exception as e:
-        raise ParseError("Can't parse line %d\n%s" % (line_no, e.message))
+        raise ParseError("Can't parse line %d\n%s" % (line_no, e))
     finally:
         if locale[0] is None:
             if sys.platform == 'win32':
                 setlocale(_LOCALE_, '')
             else:
-                resetlocale(_LOCALE_)
+                setlocale(_LOCALE_, '')
         else:
             setlocale(_LOCALE_, locale)
