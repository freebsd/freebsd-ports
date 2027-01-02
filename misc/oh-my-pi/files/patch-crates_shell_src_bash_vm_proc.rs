--- crates/shell/src/bash/vm/proc.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/shell/src/bash/vm/proc.rs
@@ -822,14 +822,14 @@
 	}
 
 	/// Code left to run: a run or a frame.
-	pub const fn has_code(&self) -> bool {
+	pub fn has_code(&self) -> bool {
 		!self.runs.is_empty() || !self.frames.is_empty()
 	}
 
 	/// Code or queued output left to settle. A fatal error can unwind every
 	/// frame while its diagnostic still waits for a writable descriptor, so
 	/// the vproc must keep getting turns until that output is out.
-	pub const fn has_work(&self) -> bool {
+	pub fn has_work(&self) -> bool {
 		self.has_code() || !self.out.is_empty()
 	}
 
