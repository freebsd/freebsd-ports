--- ../jevmalloc-0f6de6abd9d9731a29c2032f54ee5bd40628d849/jevmalloc-sys/build.rs.orig	2026-09-17 14:06:40 UTC
+++ ../jevmalloc-0f6de6abd9d9731a29c2032f54ee5bd40628d849/jevmalloc-sys/build.rs
@@ -170,7 +170,14 @@ fn main() {
 		.flatten();
 
 	let march: OsString = target_arch
-		.map(|arch| format!("-march={arch}"))
+		.filter(|arch| !arch.is_empty())
+		.map(|arch| {
+			if target.starts_with("powerpc") {
+				format!("-mcpu={}", arch.replacen("pwr", "power", 1))
+			} else {
+				format!("-march={arch}")
+			}
+		})
 		.unwrap_or_default()
 		.into();
 
