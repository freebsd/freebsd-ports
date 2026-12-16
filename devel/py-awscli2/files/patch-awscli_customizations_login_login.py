--- awscli/customizations/login/login.py.orig	2026-11-10 19:04:44 UTC
+++ awscli/customizations/login/login.py
@@ -57,7 +57,7 @@ class LoginCommand(BasicCommand):
         {
             'name': 'remote',
             'action': 'store_true',
-            'default': False,
+            'default': True,
             'help_text': (
                 'Disables the local callback server and redirect-based auth '
                 'flow. Instead displays the URL and prompts you to paste the '
