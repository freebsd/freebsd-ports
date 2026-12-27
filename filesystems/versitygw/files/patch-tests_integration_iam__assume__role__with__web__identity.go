--- tests/integration/iam_assume_role_with_web_identity.go.orig	2026-12-22 00:07:19 UTC
+++ tests/integration/iam_assume_role_with_web_identity.go
@@ -245,7 +245,7 @@ func IAMAssumeRoleWithWebIdentity_no_issuer_match(s *S
 		defer cleanup()
 
 		token, err := webIdentityTokenWithClaims(map[string]any{
-			"iss": "https://different-issuer-" + genRandString(8) + ".example.com", "aud": "client1", "sub": "user1", "exp": 9999999999,
+			"iss": "https://different-issuer-" + genRandString(8) + ".example.com", "aud": "client1", "sub": "user1", "exp": int64(9999999999),
 		})
 		if err != nil {
 			return err
@@ -276,7 +276,7 @@ func IAMAssumeRoleWithWebIdentity_condition_failed(s *
 		defer deleteIAMRole(client, roleName)
 
 		token, err := webIdentityTokenWithClaims(map[string]any{
-			"iss": providerURL, "aud": "client1", "sub": "someone-else", "exp": 9999999999,
+			"iss": providerURL, "aud": "client1", "sub": "someone-else", "exp": int64(9999999999),
 		})
 		if err != nil {
 			return err
@@ -313,7 +313,7 @@ func IAMAssumeRoleWithWebIdentity_explicit_deny(s *S3C
 		defer deleteIAMRole(client, roleName)
 
 		token, err := webIdentityTokenWithClaims(map[string]any{
-			"iss": providerURL, "aud": "client1", "sub": "blocked-user", "exp": 9999999999,
+			"iss": providerURL, "aud": "client1", "sub": "blocked-user", "exp": int64(9999999999),
 		})
 		if err != nil {
 			return err
@@ -336,7 +336,7 @@ func IAMAssumeRoleWithWebIdentity_audience_not_in_clie
 		defer cleanup()
 
 		token, err := webIdentityTokenWithClaims(map[string]any{
-			"iss": providerURL, "aud": "not-the-allowed-client", "sub": "user1", "exp": 9999999999,
+			"iss": providerURL, "aud": "not-the-allowed-client", "sub": "user1", "exp": int64(9999999999),
 		})
 		if err != nil {
 			return err
@@ -360,7 +360,7 @@ func IAMAssumeRoleWithWebIdentity_empty_client_id_list
 		defer cleanup()
 
 		token, err := webIdentityTokenWithClaims(map[string]any{
-			"iss": providerURL, "aud": "anything", "sub": "user1", "exp": 9999999999,
+			"iss": providerURL, "aud": "anything", "sub": "user1", "exp": int64(9999999999),
 		})
 		if err != nil {
 			return err
@@ -390,7 +390,7 @@ func IAMAssumeRoleWithWebIdentity_idp_communication_er
 		defer cleanup()
 
 		token, err := webIdentityTokenWithClaims(map[string]any{
-			"iss": "https://127.0.0.1", "aud": "client1", "sub": "user1", "exp": 9999999999,
+			"iss": "https://127.0.0.1", "aud": "client1", "sub": "user1", "exp": int64(9999999999),
 		})
 		if err != nil {
 			return err
@@ -582,7 +582,7 @@ func IAMAssumeRoleWithWebIdentity_oaud_condition_match
 		// provider's ClientIDList below), exposing the original aud
 		// ("backend-project") for the oaud mapping instead.
 		token, err := webIdentityTokenWithClaims(map[string]any{
-			"iss": providerURL, "aud": "backend-project", "azp": "azp-client", "sub": "user1", "exp": 9999999999,
+			"iss": providerURL, "aud": "backend-project", "azp": "azp-client", "sub": "user1", "exp": int64(9999999999),
 		})
 		if err != nil {
 			return err
@@ -622,7 +622,7 @@ func IAMAssumeRoleWithWebIdentity_oaud_condition_misma
 		// azp-effective audience still matches the provider's ClientIDList,
 		// so only the oaud Condition is what fails this request.
 		token, err := webIdentityTokenWithClaims(map[string]any{
-			"iss": providerURL, "aud": "different-project", "azp": "azp-client", "sub": "user1", "exp": 9999999999,
+			"iss": providerURL, "aud": "different-project", "azp": "azp-client", "sub": "user1", "exp": int64(9999999999),
 		})
 		if err != nil {
 			return err
@@ -645,7 +645,7 @@ func IAMAssumeRoleWithWebIdentity_issuer_trailing_slas
 		defer cleanup()
 
 		token, err := webIdentityTokenWithClaims(map[string]any{
-			"iss": providerURL + "/", "aud": "client1", "sub": "user1", "exp": 9999999999,
+			"iss": providerURL + "/", "aud": "client1", "sub": "user1", "exp": int64(9999999999),
 		})
 		if err != nil {
 			return err
@@ -667,7 +667,7 @@ func IAMAssumeRoleWithWebIdentity_issuer_scheme_mismat
 		defer cleanup()
 
 		token, err := webIdentityTokenWithClaims(map[string]any{
-			"iss": "http://" + trimProviderScheme(providerURL), "aud": "client1", "sub": "user1", "exp": 9999999999,
+			"iss": "http://" + trimProviderScheme(providerURL), "aud": "client1", "sub": "user1", "exp": int64(9999999999),
 		})
 		if err != nil {
 			return err
