--- python/oxyde/tests/unit/test_sqlite_extensions.py.orig	2026-11-19 20:30:56 UTC
+++ python/oxyde/tests/unit/test_sqlite_extensions.py
@@ -85,6 +85,9 @@ async def test_extension_loaded_on_every_pool_connecti
 
 
 @pytest.mark.asyncio
+@pytest.mark.skipif(
+    sys.platform.startswith("freebsd"), reason="SQLite aborts on an invalid extension"
+)
 async def test_invalid_extension_fails_pool_initialization(tmp_path):
     database = AsyncDatabase(
         "sqlite::memory:",
