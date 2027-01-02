--- crates/xfs/src/fs/native/other.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/xfs/src/fs/native/other.rs
@@ -69,7 +69,7 @@
 			Detail::Minimal => (None, None),
 			Detail::Full => (
 				(file_type == FileType::File).then_some(st.st_size as u64),
-				Some(nanos(st.st_mtime as i64, 0)),
+				Some(nanos(st.st_mtime as i64, st.st_mtime_nsec as i64)),
 			),
 		};
 		out.push(name, file_type, size, mtime, 0);
@@ -116,8 +116,8 @@
 		stamp:     Stamp {
 			dev:   st.st_dev as u64,
 			ino:   st.st_ino as u64,
-			mtime: nanos(st.st_mtime as i64, 0),
-			ctime: nanos(st.st_ctime as i64, 0),
+			mtime: nanos(st.st_mtime as i64, st.st_mtime_nsec as i64),
+			ctime: nanos(st.st_ctime as i64, st.st_ctime_nsec as i64),
 		},
 	}
 }
