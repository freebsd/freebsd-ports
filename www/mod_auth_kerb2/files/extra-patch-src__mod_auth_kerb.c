--- src/mod_auth_kerb.c.orig	2008-12-04 10:14:03 UTC
+++ src/mod_auth_kerb.c
@@ -1319,7 +1319,7 @@ authenticate_user_gss(request_rec *r, kerb_auth_config
   gss_name_t client_name = GSS_C_NO_NAME;
   gss_cred_id_t delegated_cred = GSS_C_NO_CREDENTIAL;
   OM_uint32 (KRB5_LIB_FUNCTION *accept_sec_token)
-     			 (OM_uint32 *, gss_ctx_id_t *, const gss_cred_id_t,
+     			 (OM_uint32 *, gss_ctx_id_t *, gss_const_cred_id_t,
 			 const gss_buffer_t, const gss_channel_bindings_t,
 			 gss_name_t *, gss_OID *, gss_buffer_t, OM_uint32 *,
 			 OM_uint32 *, gss_cred_id_t *);
