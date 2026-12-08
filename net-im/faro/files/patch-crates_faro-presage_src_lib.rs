--- crates/faro-presage/src/lib.rs.orig	2026-11-12 13:13:35 UTC
+++ crates/faro-presage/src/lib.rs
@@ -15,6 +15,7 @@ mod link;
 mod backend;
 mod convert;
 mod link;
+mod storage;
 pub mod transfer;
 
 use std::path::Path;
