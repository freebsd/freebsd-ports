--- src/Agent.Worker/ContainerOperationProviderEnhanced.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/ContainerOperationProviderEnhanced.cs
@@ -190,8 +190,8 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
 
                 // Future: Set this client id. This is the MSI client ID.
                 ChainedTokenCredential credential = isDebugMode
-                    ? new ChainedTokenCredential(new ManagedIdentityCredential(clientId: null), new VisualStudioCredential(), new AzureCliCredential())
-                    : new ChainedTokenCredential(new ManagedIdentityCredential(clientId: null));
+                    ? new ChainedTokenCredential(new ManagedIdentityCredential(new ManagedIdentityCredentialOptions(null)), new VisualStudioCredential(), new AzureCliCredential())
+                    : new ChainedTokenCredential(new ManagedIdentityCredential(new ManagedIdentityCredentialOptions(null)));
                 
                 AccessToken accessToken = await credential.GetTokenAsync(new TokenRequestContext(new[] {
                 "https://management.core.windows.net/"
