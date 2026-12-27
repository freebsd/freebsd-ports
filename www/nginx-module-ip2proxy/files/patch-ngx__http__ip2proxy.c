--- ngx_http_ip2proxy.c.orig	2025-02-04 07:32:35 UTC
+++ ngx_http_ip2proxy.c
@@ -369,7 +369,7 @@ ngx_http_ip2proxy_database(ngx_conf_t *cf, ngx_command
 	ip2proxy_bin_handler = gcf->handler;
 
 	if (gcf->handler == NULL) {
-		ngx_conf_log_error(NGX_LOG_EMERG, cf, 0, "Unable to open database file \"%s\".", &value[1].data);
+		ngx_conf_log_error(NGX_LOG_EMERG, cf, 0, "Unable to open database file \"%V\".", &value[1]);
 		return NGX_CONF_ERROR;
 	}
 
