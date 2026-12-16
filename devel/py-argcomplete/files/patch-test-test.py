% sed -i .orig 's|python3|%%PYTHON_CMD%%|' test/test.py

--- test/test.py.orig	2020-02-02 00:00:00 UTC
+++ test/test.py
@@ -1810,15 +1810,15 @@ class TestBashZshGlobalBase(TestBashZshBase):
 
     def test_python_completion(self):
         self.sh.run_command("cd " + TEST_DIR)
-        self.assertEqual(self.sh.run_command("python3 ./prog basic f\t"), "foo\r\n")
+        self.assertEqual(self.sh.run_command("%%PYTHON_CMD%% ./prog basic f\t"), "foo\r\n")
 
     def test_python_filename_completion(self):
         self.sh.run_command("cd " + TEST_DIR)
-        self.assertEqual(self.sh.run_command("python3 ./pro\tbasic f\t"), "foo\r\n")
+        self.assertEqual(self.sh.run_command("%%PYTHON_CMD%% ./pro\tbasic f\t"), "foo\r\n")
 
     def test_python_stuck(self):
         self.sh.run_command("cd " + TEST_DIR)
-        self.sh.run_command("python3 ./stuck no\t-input")
+        self.sh.run_command("%%PYTHON_CMD%% ./stuck no\t-input")
 
     def test_python_not_executable(self):
         """Test completing a script that cannot be run directly."""
@@ -1830,7 +1830,7 @@ class TestBashZshGlobalBase(TestBashZshBase):
             # Ensure prog is no longer able to be run as "./prog".
             self.assertIn("<<126>>", self.sh.run_command('./prog; echo "<<$?>>"'))
             # Ensure completion still functions when run via python.
-            self.assertEqual(self.sh.run_command("python3 ./prog basic f\t"), "foo\r\n")
+            self.assertEqual(self.sh.run_command("%%PYTHON_CMD%% ./prog basic f\t"), "foo\r\n")
 
     def test_python_module(self):
         """Test completing a module run with python -m."""
@@ -1843,7 +1843,7 @@ class TestBashZshGlobalBase(TestBashZshBase):
             self.sh.run_command("cd " + shlex.quote(os.getcwd()))
             # Python 3.10 rejects -P, so Tab leaves the prefix for the user to finish.
             suffix = "oo" if sys.version_info < (3, 11) else ""
-            self.assertEqual(self.sh.run_command("python3 -m package.prog basic f\t" + suffix), "foo\r\n")
+            self.assertEqual(self.sh.run_command("%%PYTHON_CMD%% -m package.prog basic f\t" + suffix), "foo\r\n")
 
     def _test_console_script(self, package=False, wheel=False):
         with TempDir(prefix="test_dir_py", dir="."):
@@ -1885,8 +1885,8 @@ class TestBashGlobal(TestBash, TestBashZshGlobalBase):
     def test_nounset(self):
         super().test_nounset()
         self.assertEqual(self.sh.run_command("\t"), "")
-        self.assertEqual(self.sh.run_command("python3'a \t\x15echo ok"), "ok\r\n")
-        self.assertEqual(self.sh.run_command("python3 -m\t\x15echo ok"), "ok\r\n")
+        self.assertEqual(self.sh.run_command("%%PYTHON_CMD%%'a \t\x15echo ok"), "ok\r\n")
+        self.assertEqual(self.sh.run_command("%%PYTHON_CMD%% -m\t\x15echo ok"), "ok\r\n")
         self.test_redirection_completion()
         with TempDir(prefix="test_dir_nounset", dir="."):
             self.sh.run_command("cd " + os.getcwd())
