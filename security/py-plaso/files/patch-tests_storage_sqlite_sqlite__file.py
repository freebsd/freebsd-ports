--- tests/storage/sqlite/sqlite_file.py.orig	2026-10-27 08:18:12 UTC
+++ tests/storage/sqlite/sqlite_file.py
@@ -145,7 +145,7 @@ class SQLiteStorageFileTest(test_lib.StorageTestCase):
                 )
                 self.assertEqual(len(containers), 1)
 
-                filter_expression = 'md5_hash == "8f0bf95a7959baad9666b21a7feed79d"'
+                filter_expression = 'md5_hash == \'8f0bf95a7959baad9666b21a7feed79d\''
                 containers = list(
                     test_store._GetAttributeContainersWithFilter(
                         event_data_stream.CONTAINER_TYPE,
@@ -155,7 +155,7 @@ class SQLiteStorageFileTest(test_lib.StorageTestCase):
                 )
                 self.assertEqual(len(containers), 1)
 
-                filter_expression = 'md5_hash != "8f0bf95a7959baad9666b21a7feed79d"'
+                filter_expression = 'md5_hash != \'8f0bf95a7959baad9666b21a7feed79d\''
                 containers = list(
                     test_store._GetAttributeContainersWithFilter(
                         event_data_stream.CONTAINER_TYPE,
@@ -377,7 +377,7 @@ class SQLiteStorageFileTest(test_lib.StorageTestCase):
                 )
                 self.assertEqual(len(containers), 1)
 
-                filter_expression = 'md5_hash == "8f0bf95a7959baad9666b21a7feed79d"'
+                filter_expression = 'md5_hash == \'8f0bf95a7959baad9666b21a7feed79d\''
                 containers = list(
                     test_store.GetAttributeContainers(
                         event_data_stream.CONTAINER_TYPE,
@@ -386,7 +386,7 @@ class SQLiteStorageFileTest(test_lib.StorageTestCase):
                 )
                 self.assertEqual(len(containers), 1)
 
-                filter_expression = 'md5_hash != "8f0bf95a7959baad9666b21a7feed79d"'
+                filter_expression = 'md5_hash != \'8f0bf95a7959baad9666b21a7feed79d\''
                 containers = list(
                     test_store.GetAttributeContainers(
                         event_data_stream.CONTAINER_TYPE,
