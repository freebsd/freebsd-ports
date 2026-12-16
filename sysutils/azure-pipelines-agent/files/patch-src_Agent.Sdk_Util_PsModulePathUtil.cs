--- src/Agent.Sdk/Util/PsModulePathUtil.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Sdk/Util/PsModulePathUtil.cs
@@ -11,7 +11,7 @@ namespace Agent.Sdk.Util
         [SupportedOSPlatform("windows")]
         public static bool ContainsPowershellCoreLocations(string psModulePath)
         {
-            if (psModulePath.IsNullOrEmpty())
+            if (string.IsNullOrEmpty(psModulePath))
             {
                 return false;
             }
