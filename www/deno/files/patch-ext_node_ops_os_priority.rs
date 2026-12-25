--- ext/node/ops/os/priority.rs	2026-12-07 15:28:39 UTC
+++ ext/node/ops/os/priority.rs
@@ -21,12 +21,20 @@ mod impl_ {
   use libc::PRIO_PROCESS;
   use libc::id_t;
 
+  // The id argument of get/setpriority is a signed integer on some systems
+  // (FreeBSD): a pid beyond its range is no process
+  fn who<T: TryFrom<id_t>>(pid: u32) -> Result<T, super::PriorityError> {
+    T::try_from(pid as id_t)
+      .map_err(|_| std::io::Error::from_raw_os_error(libc::ESRCH).into())
+  }
+
   // Ref: https://github.com/libuv/libuv/blob/55376b044b74db40772e8a6e24d67a8673998e02/src/unix/core.c#L1533-L1547
   pub fn get_priority(pid: u32) -> Result<i32, super::PriorityError> {
+    let who = who(pid)?;
     set_errno(Errno(0));
     match (
       // SAFETY: libc::getpriority is unsafe
-      unsafe { libc::getpriority(PRIO_PROCESS, pid as id_t) },
+      unsafe { libc::getpriority(PRIO_PROCESS, who) },
       errno(),
     ) {
       (-1, Errno(0)) => Ok(-1),
@@ -39,8 +47,9 @@ mod impl_ {
     pid: u32,
     priority: i32,
   ) -> Result<(), super::PriorityError> {
+    let who = who(pid)?;
     // SAFETY: libc::setpriority is unsafe
-    match unsafe { libc::setpriority(PRIO_PROCESS, pid as id_t, priority) } {
+    match unsafe { libc::setpriority(PRIO_PROCESS, who, priority) } {
       -1 => Err(std::io::Error::last_os_error().into()),
       _ => Ok(()),
     }
