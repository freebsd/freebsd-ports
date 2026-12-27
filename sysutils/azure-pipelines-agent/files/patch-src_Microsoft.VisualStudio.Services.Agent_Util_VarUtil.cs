--- src/Microsoft.VisualStudio.Services.Agent/Util/VarUtil.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Microsoft.VisualStudio.Services.Agent/Util/VarUtil.cs
@@ -63,6 +63,8 @@ namespace Microsoft.VisualStudio.Services.Agent.Util
                         return "ARM";
                     case Architecture.Arm64:
                         return "ARM64";
+                    case Architecture.Ppc64le:
+                        return "PPC64LE";
                     default:
                         throw new NotSupportedException(); // Should never reach here.
                 }
