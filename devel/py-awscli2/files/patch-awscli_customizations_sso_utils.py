--- awscli/customizations/sso/utils.py.orig	2026-11-10 19:04:44 UTC
+++ awscli/customizations/sso/utils.py
@@ -61,7 +61,7 @@ LOGIN_ARGS = [
     {
         'name': 'no-browser',
         'action': 'store_true',
-        'default': False,
+        'default': True,
         'help_text': (
             'Disables automatically opening the verification URL in the '
             'default browser.'
@@ -70,7 +70,7 @@ LOGIN_ARGS = [
     {
         'name': 'use-device-code',
         'action': 'store_true',
-        'default': False,
+        'default': True,
         'help_text': (
             'Uses the Device Code authorization grant and login flow '
             'instead of the Authorization Code flow.'
