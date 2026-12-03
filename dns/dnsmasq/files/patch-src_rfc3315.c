Cherry-pick dnsmasq commit a627a7847ffa50eefedfe8cf842522a2c12e36c4.
CVE-2026-93009.

--- src/rfc3315.c.orig	2026-06-04 11:47:22 UTC
+++ src/rfc3315.c
@@ -502,7 +502,7 @@ static int dhcp6_no_relay(struct state *state, int msg
  
        state->fqdn_flags &= ~0x04;
 
-       if (len != 0 && len < 255)
+       if (len >= 1 && len < 255)
 	 {
 	   unsigned char *pp, *op = opt6_ptr(opt, 1);
 	   char *pq = daemon->dhcp_buff;
