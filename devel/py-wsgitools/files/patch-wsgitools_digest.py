Description: Return False from AbstractTokenGenerator.check_password() when
  the token generator has no token for the user (it returns None), instead
  of passing None to compare_digest(), which raised TypeError, e.g. for a
  Basic auth login with an unknown user name.
Issue ID: none
Changeset: https://git.subdivi.de/~helmut/wsgitools.git/commit/?id=370715e647f2f3a96343cf71e60dc27424f9c775
TODO: Drop when updating to a release after 0.3.1.

--- wsgitools/digest.py.orig	2020-03-09 16:20:38 UTC
+++ wsgitools/digest.py
@@ -187,7 +187,10 @@ class AbstractTokenGenerator(object):
         assert isinstance(username, str)
         assert isinstance(password, str)
         token = "%s:%s:%s" % (username, self.realm, password)
-        return compare_digest(md5hex(token), self(username))
+        expected = self(username)
+        if expected is None:
+            return False
+        return compare_digest(md5hex(token), expected)
 
 __all__.append("AuthTokenGenerator")
 class AuthTokenGenerator(AbstractTokenGenerator):
