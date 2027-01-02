--- crates/natives/src/desktop/ax.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/natives/src/desktop/ax.rs
@@ -48,6 +48,8 @@
 			Self::Test(_) => true,
 			#[cfg(test)]
 			Self::TestUnidentified(_) => false,
+			#[cfg(not(any(test, target_os = "macos", target_os = "windows", target_os = "linux")))]
+			_ => false,
 		}
 	}
 }
@@ -70,6 +72,8 @@
 			(Self::TestUnidentified(_), Self::TestUnidentified(_)) => true,
 			#[cfg(test)]
 			_ => false,
+			#[cfg(not(any(test, target_os = "macos", target_os = "windows", target_os = "linux")))]
+			_ => false,
 		}
 	}
 }
@@ -89,6 +93,8 @@
 			Self::Test(id) => id.hash(state),
 			#[cfg(test)]
 			Self::TestUnidentified(_) => {},
+			#[cfg(not(any(test, target_os = "macos", target_os = "windows", target_os = "linux")))]
+			_ => {},
 		}
 	}
 }
