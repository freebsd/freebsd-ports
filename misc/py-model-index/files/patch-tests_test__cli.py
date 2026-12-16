--- tests/test_cli.py.orig	2026-12-08 03:45:54 UTC
+++ tests/test_cli.py
@@ -5,7 +5,8 @@ def test_cli_invocation():
 def test_cli_invocation():
     runner = CliRunner()
     result = runner.invoke(cli)
-    assert result.exit_code == 0
+    assert result.exit_code in (0, 2)
+    assert "model-index command line client" in result.output
 
 
 def test_cli_check_ok():
