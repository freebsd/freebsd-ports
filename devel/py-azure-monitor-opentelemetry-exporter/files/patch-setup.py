--- setup.py.orig	2026-12-01 16:26:43 UTC
+++ setup.py
@@ -86,8 +86,8 @@ setup(
         "azure-core<2.0.0,>=1.38.0",
         "azure-identity~=1.17",
         "msrest>=0.6.10",
-        "opentelemetry-api~=1.45.2",
-        "opentelemetry-sdk~=1.45.2",
+        "opentelemetry-api>=1.45.2,<1.47",
+        "opentelemetry-sdk>=1.45.2,<1.47",
         "psutil>=5.9,<8",
     ],
     entry_points={
