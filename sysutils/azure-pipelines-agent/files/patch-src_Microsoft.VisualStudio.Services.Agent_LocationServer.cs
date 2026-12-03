--- src/Microsoft.VisualStudio.Services.Agent/LocationServer.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Microsoft.VisualStudio.Services.Agent/LocationServer.cs
@@ -59,10 +59,10 @@ namespace Microsoft.VisualStudio.Services.Agent
             }
         }
 
-        public async Task<ConnectionData> GetConnectionDataAsync()
+        public Task<ConnectionData> GetConnectionDataAsync()
         {
             CheckConnection();
-            return await _locationClient.GetConnectionDataAsync(ConnectOptions.None, 0);
+            return _locationClient.GetConnectionDataAsync(ConnectOptions.None, 0);
         }
     }
 }
\ No newline at end of file
