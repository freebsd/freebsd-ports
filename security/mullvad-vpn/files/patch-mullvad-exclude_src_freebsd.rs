--- mullvad-exclude/src/freebsd.rs.orig	2026-12-27 00:00:00 UTC
+++ mullvad-exclude/src/freebsd.rs
@@ -0,0 +1,148 @@
+//! Launch a program outside the tunnel on FreeBSD.
+//!
+//! This program is installed setuid root. Excluded programs belong to a group that is allowed to
+//! bypass the tunnel by the firewall, and use a separate routing table. Both are set up by the
+//! daemon, see `talpid_routing::exclusion`, and inherited by child processes.
+
+use nix::unistd::{
+    Gid, Group, execvp, getgid, getgroups, getresuid, getuid, setgroups, setresgid, setresuid,
+    setuid,
+};
+use std::{
+    convert::Infallible,
+    env,
+    error::Error as StdError,
+    ffi::{CString, NulError},
+    fs, io,
+    os::unix::ffi::OsStringExt,
+    process,
+};
+
+/// Group of excluded programs
+const GROUP_NAME: &str = "mullvad-exclude";
+
+/// Contains the number of the routing table for excluded programs
+const FIB_PATH: &str = "/var/run/mullvad-vpn-exclude.fib";
+
+unsafe extern "C" {
+    /// See setfib(2).
+    fn setfib(fib: libc::c_int) -> libc::c_int;
+}
+
+#[derive(thiserror::Error, Debug)]
+enum Error {
+    #[error("Invalid arguments")]
+    InvalidArguments,
+
+    #[error("Split tunneling is not available, make sure that mullvad_daemon is running")]
+    NoRoutingTable(#[source] io::Error),
+
+    #[error("{FIB_PATH} is invalid")]
+    InvalidRoutingTable,
+
+    #[error("Failed to set the routing table")]
+    SetFib(#[source] io::Error),
+
+    #[error("Failed to look up the group {GROUP_NAME}")]
+    FindGroup(#[source] nix::Error),
+
+    #[error("The group {GROUP_NAME} does not exist")]
+    NoGroup,
+
+    #[error("Failed to set the groups of the process")]
+    SetGroups(#[source] nix::Error),
+
+    #[error("Failed to drop root user privileges for the process")]
+    DropRootUid(#[source] nix::Error),
+
+    #[error("Root user privileges were not dropped")]
+    StillPrivileged,
+
+    #[error("Failed to launch the process")]
+    Exec(#[source] nix::Error),
+
+    #[error("An argument contains interior nul bytes")]
+    ArgumentNul(#[source] NulError),
+}
+
+pub fn main() {
+    let Err(error) = run();
+
+    if let Error::InvalidArguments = error {
+        eprintln!("Usage: {} COMMAND [ARGS]", env!("CARGO_PKG_NAME"));
+        process::exit(1);
+    }
+    eprintln!("Error: {error}");
+    let mut source = error.source();
+    while let Some(error) = source {
+        eprintln!("Caused by: {error}");
+        source = error.source();
+    }
+    process::exit(1);
+}
+
+fn run() -> Result<Infallible, Error> {
+    let args = env::args_os()
+        .skip(1)
+        .map(|arg| CString::new(arg.into_vec()))
+        .collect::<Result<Vec<_>, _>>()
+        .map_err(Error::ArgumentNul)?;
+    let program = args.first().ok_or(Error::InvalidArguments)?;
+
+    set_routing_table()?;
+    set_groups()?;
+    drop_root_user()?;
+
+    execvp(program, &args).map_err(Error::Exec)
+}
+
+fn set_routing_table() -> Result<(), Error> {
+    let fib: libc::c_int = fs::read_to_string(FIB_PATH)
+        .map_err(Error::NoRoutingTable)?
+        .trim()
+        .parse()
+        .map_err(|_| Error::InvalidRoutingTable)?;
+    // The first table is the one with the routes through the tunnel.
+    if fib < 1 {
+        return Err(Error::InvalidRoutingTable);
+    }
+    // SAFETY: No pointers are passed.
+    if unsafe { setfib(fib) } != 0 {
+        return Err(Error::SetFib(io::Error::last_os_error()));
+    }
+    Ok(())
+}
+
+/// Replace the primary group, and keep the previous one as a supplementary group.
+fn set_groups() -> Result<(), Error> {
+    let excluded = Group::from_name(GROUP_NAME)
+        .map_err(Error::FindGroup)?
+        .ok_or(Error::NoGroup)?
+        .gid;
+
+    // Before FreeBSD 15, the first entry is the effective group.
+    let mut groups: Vec<Gid> = vec![excluded, getgid()];
+    for group in getgroups().map_err(Error::SetGroups)? {
+        if !groups.contains(&group) {
+            groups.push(group);
+        }
+    }
+    setgroups(&groups).map_err(Error::SetGroups)?;
+    // The real and the effective group have to be the same. Otherwise, the program would be
+    // considered as setgid.
+    setresgid(excluded, excluded, excluded).map_err(Error::SetGroups)
+}
+
+fn drop_root_user() -> Result<(), Error> {
+    let user = getuid();
+    setresuid(user, user, user).map_err(Error::DropRootUid)?;
+
+    let users = getresuid().map_err(Error::DropRootUid)?;
+    let is_dropped = [users.real, users.effective, users.saved]
+        .iter()
+        .all(|id| *id == user);
+    if !is_dropped || (!user.is_root() && setuid(nix::unistd::Uid::from_raw(0)).is_ok()) {
+        return Err(Error::StillPrivileged);
+    }
+    Ok(())
+}
