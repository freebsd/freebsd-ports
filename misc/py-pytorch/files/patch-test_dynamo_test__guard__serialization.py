--- test/dynamo/test_guard_serialization.py.orig	2026-12-17 17:13:06 UTC
+++ test/dynamo/test_guard_serialization.py
@@ -5742,6 +5742,7 @@ class TestGuardSerialization(TestGuardSerializationBas
     @unittest.skipIf(
         not torch.distributed.is_available(), "Torch distributed is not available"
     )
+    @unittest.skipIf(sys.platform.startswith("freebsd"), "Gloo does not support FreeBSD")
     def test_ddp_module(self):
         import torch.distributed as dist
 
@@ -5863,6 +5864,7 @@ class TestGuardSerialization(TestGuardSerializationBas
     @unittest.skipIf(
         not torch.distributed.is_available(), "Torch distributed is not available"
     )
+    @unittest.skipIf(sys.platform.startswith("freebsd"), "Gloo does not support FreeBSD")
     def test_unserializable_sharded_tensor(self):
         import torch.distributed as dist
 
@@ -5971,6 +5973,7 @@ class TestGuardSerialization(TestGuardSerializationBas
     @unittest.skipIf(
         not torch.distributed.is_available(), "Torch distributed is not available"
     )
+    @unittest.skipIf(sys.platform.startswith("freebsd"), "Gloo does not support FreeBSD")
     def test_unused_process_group(self):
         import torch.distributed as dist
 
