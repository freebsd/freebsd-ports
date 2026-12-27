--- test/dynamo/test_ctx_manager.py.orig	2026-12-17 17:13:06 UTC
+++ test/dynamo/test_ctx_manager.py
@@ -433,6 +433,7 @@ class CtxManagerTests(torch._dynamo.test_case.TestCase
             opt_fn(a)
         self.assertEqual(cnts.frame_count, 2)
 
+    @unittest.skipIf(sys.platform.startswith("freebsd"), "Kineto causes SIGABRT on FreeBSD")
     def test_torch_profiler(self):
         # wrap torch.profiler.* as NullContextVariable and do nothing
         def fn(x):
@@ -453,6 +454,7 @@ class CtxManagerTests(torch._dynamo.test_case.TestCase
         self.assertTrue(same(ref, res))
         self.assertEqual(cnts.frame_count, 2)
 
+    @unittest.skipIf(sys.platform.startswith("freebsd"), "Kineto causes SIGABRT on FreeBSD")
     def test_autograd_profiler(self):
         # wrap torch.autograd.profiler.* as NullContextVariable and do nothing
         def fn(x):
@@ -473,6 +475,7 @@ class CtxManagerTests(torch._dynamo.test_case.TestCase
         self.assertTrue(same(ref, res))
         self.assertEqual(cnts.frame_count, 2)
 
+    @unittest.skipIf(sys.platform.startswith("freebsd"), "Kineto causes SIGABRT on FreeBSD")
     def test_autograd_profiler_enabled(self):
         def fn(x):
             if torch.autograd._profiler_enabled():
@@ -2078,6 +2081,7 @@ class GraphModule(torch.nn.Module):
         opt_f = torch.compile(f, backend="eager")
         opt_f(torch.randn(2, 2))
 
+    @unittest.skipIf(sys.platform.startswith("freebsd"), "Kineto causes SIGABRT on FreeBSD")
     def test_torch_profiler_use_after_with_block(self):
         counters.clear()
 
