--- src/Agent.Plugins/TestResultParser/Gateway/LogParserGateway.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/TestResultParser/Gateway/LogParserGateway.cs
@@ -31,6 +31,7 @@ namespace Agent.Plugins.Log.TestResultParser.Plugin
                     Subscribe(parser.Parse);
                 }
             });
+            return;
         }
 
         /// <inheritdoc />
