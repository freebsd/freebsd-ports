--- awscli/customizations/wizard/ui/layout.py.orig	2026-11-27 19:07:18 UTC
+++ awscli/customizations/wizard/ui/layout.py
@@ -283,8 +283,9 @@ class ToolbarView(BaseToolbarView):
     CONDITION = prompt_has_details | error_bar_enabled
 
     def __init__(self):
-        self.content = to_container(self.create_window(self.help_text))
-        self.filter = to_filter(self.CONDITION)
+        ConditionalContainer.__init__(
+            self, self.create_window(self.help_text), self.CONDITION
+        )
 
     def create_window(self, help_text):
         text_control = FormattedTextControl(text=lambda: help_text)
