--- core/src/ndmp/ndml_conn.c.orig	2026-12-21 12:39:13.545336000 -0800
+++ core/src/ndmp/ndml_conn.c	2026-12-21 12:39:32.597075000 -0800
@@ -764,7 +764,7 @@
     }
   }
   if (nmb->header.error == NDMP0_NO_ERR) {
-    if (!(*xdr_body)(&conn->xdrs, &nmb->body, 0)) {
+    if (!(*xdr_body)(&conn->xdrs, &nmb->body)) {
       ndmconn_abort(conn);
       return ndmconn_set_err_msg(conn, "xdr-body");
     }
