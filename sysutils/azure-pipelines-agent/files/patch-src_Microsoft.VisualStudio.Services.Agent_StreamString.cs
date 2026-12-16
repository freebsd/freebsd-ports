--- src/Microsoft.VisualStudio.Services.Agent/StreamString.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Microsoft.VisualStudio.Services.Agent/StreamString.cs
@@ -46,6 +46,7 @@ namespace Microsoft.VisualStudio.Services.Agent
             byte[] int32Bytes = BitConverter.GetBytes(value);
             Task op = _ioStream.WriteAsync(int32Bytes, 0, sizeof(Int32), cancellationToken);
             await op.WithCancellation(cancellationToken);
+            return;
         }
 
         const int MaxStringSize = 50 * 1000000;
