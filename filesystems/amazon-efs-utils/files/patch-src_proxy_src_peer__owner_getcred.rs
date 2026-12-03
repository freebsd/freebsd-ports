--- /dev/null
+++ src/proxy/src/peer_owner/getcred.rs
@@ -0,0 +1,152 @@
+//! The TCP socket owner from FreeBSD's `net.inet.tcp.getcred` and
+//! `net.inet6.tcp6.getcred` sysctls, the lookup identd uses. The kernel finds the
+//! connection by its 4-tuple and returns the socket credential as an `xucred`.
+//! Reading it needs PRIV_NETINET_GETCRED, so a non-root caller gets EPERM.
+
+use std::io;
+use std::mem;
+use std::net::{SocketAddr, SocketAddrV4, SocketAddrV6};
+
+use super::SocketOwner;
+
+/// Read the credential of the live socket from `peer` to `listen`.
+pub(super) fn socket_owner(
+    peer: SocketAddr,
+    listen: SocketAddr,
+) -> io::Result<Option<SocketOwner>> {
+    // The kernel looks up the socket whose local end is addrs[0] and foreign end
+    // is addrs[1]: the client's socket, not the one the proxy accepted.
+    let result = match (peer, listen) {
+        (SocketAddr::V4(p), SocketAddr::V4(l)) => getcred(
+            b"net.inet.tcp.getcred\0",
+            &[sockaddr_in(&p), sockaddr_in(&l)],
+        ),
+        (p, l) => getcred(
+            b"net.inet6.tcp6.getcred\0",
+            &[sockaddr_in6(&to_v6(p)), sockaddr_in6(&to_v6(l))],
+        ),
+    };
+    match result {
+        Ok(xuc) if xuc.cr_version == libc::XUCRED_VERSION => {
+            Ok(Some(SocketOwner { uid: xuc.cr_uid }))
+        }
+        Ok(xuc) => Err(io::Error::new(
+            io::ErrorKind::InvalidData,
+            format!("unexpected xucred version {}", xuc.cr_version),
+        )),
+        Err(e) if e.raw_os_error() == Some(libc::ENOENT) => Ok(None),
+        Err(e) => Err(e),
+    }
+}
+
+fn getcred<T>(name: &[u8], addrs: &[T; 2]) -> io::Result<libc::xucred> {
+    // SAFETY: xucred is plain data; all-zero is a valid value.
+    let mut xuc: libc::xucred = unsafe { mem::zeroed() };
+    let mut len: libc::size_t = mem::size_of::<libc::xucred>();
+    // SAFETY: name is NUL-terminated, oldp/oldlenp describe xuc, newp/newlen
+    // describe addrs.
+    let rc = unsafe {
+        libc::sysctlbyname(
+            name.as_ptr().cast(),
+            (&mut xuc as *mut libc::xucred).cast(),
+            &mut len,
+            addrs.as_ptr().cast(),
+            mem::size_of_val(addrs),
+        )
+    };
+    if rc != 0 {
+        return Err(io::Error::last_os_error());
+    }
+    if len != mem::size_of::<libc::xucred>() {
+        return Err(io::Error::new(
+            io::ErrorKind::InvalidData,
+            format!("short xucred: {len} bytes"),
+        ));
+    }
+    Ok(xuc)
+}
+
+fn to_v6(addr: SocketAddr) -> SocketAddrV6 {
+    match addr {
+        SocketAddr::V4(a) => SocketAddrV6::new(a.ip().to_ipv6_mapped(), a.port(), 0, 0),
+        SocketAddr::V6(a) => a,
+    }
+}
+
+fn sockaddr_in(addr: &SocketAddrV4) -> libc::sockaddr_in {
+    // SAFETY: sockaddr_in is plain data; all-zero is a valid value.
+    let mut sin: libc::sockaddr_in = unsafe { mem::zeroed() };
+    sin.sin_len = mem::size_of::<libc::sockaddr_in>() as u8;
+    sin.sin_family = libc::AF_INET as libc::sa_family_t;
+    sin.sin_port = addr.port().to_be();
+    sin.sin_addr.s_addr = u32::from_ne_bytes(addr.ip().octets());
+    sin
+}
+
+fn sockaddr_in6(addr: &SocketAddrV6) -> libc::sockaddr_in6 {
+    // SAFETY: sockaddr_in6 is plain data; all-zero is a valid value.
+    let mut sin6: libc::sockaddr_in6 = unsafe { mem::zeroed() };
+    sin6.sin6_len = mem::size_of::<libc::sockaddr_in6>() as u8;
+    sin6.sin6_family = libc::AF_INET6 as libc::sa_family_t;
+    sin6.sin6_port = addr.port().to_be();
+    sin6.sin6_addr.s6_addr = addr.ip().octets();
+    sin6.sin6_scope_id = addr.scope_id();
+    sin6
+}
+
+#[cfg(test)]
+mod test {
+    use super::*;
+    use std::net::{TcpListener, TcpStream};
+
+    fn is_root() -> bool {
+        unsafe { libc::geteuid() == 0 }
+    }
+
+    fn check_live_connection(bind: &str) {
+        let listener = match TcpListener::bind(bind) {
+            Ok(l) => l,
+            Err(_) => return, // no such address family on this host
+        };
+        let listen = listener.local_addr().unwrap();
+        let client = TcpStream::connect(listen).unwrap();
+        let (_server, _) = listener.accept().unwrap();
+        let peer = client.local_addr().unwrap();
+
+        match socket_owner(peer, listen) {
+            Ok(owner) if is_root() => assert_eq!(owner, Some(SocketOwner { uid: 0 })),
+            Err(e) if !is_root() => assert_eq!(e.raw_os_error(), Some(libc::EPERM), "{e}"),
+            other => panic!("unexpected result {other:?}"),
+        }
+    }
+
+    #[test]
+    fn reads_the_owner_of_a_v4_connection() {
+        check_live_connection("127.0.0.1:0");
+    }
+
+    #[test]
+    fn reads_the_owner_of_a_v6_connection() {
+        check_live_connection("[::1]:0");
+    }
+
+    #[test]
+    fn unknown_connection_is_not_found() {
+        if !is_root() {
+            return;
+        }
+        let listener = TcpListener::bind("127.0.0.1:0").unwrap();
+        let listen = listener.local_addr().unwrap();
+        // Nothing connected from this peer.
+        let peer: SocketAddr = "127.0.0.1:1".parse().unwrap();
+        assert_eq!(socket_owner(peer, listen).unwrap(), None);
+    }
+
+    #[test]
+    fn sockaddr_in_is_network_order() {
+        let sin = sockaddr_in(&"127.0.0.1:2049".parse().unwrap());
+        assert_eq!(sin.sin_len as usize, mem::size_of::<libc::sockaddr_in>());
+        assert_eq!(u16::from_be(sin.sin_port), 2049);
+        assert_eq!(sin.sin_addr.s_addr.to_ne_bytes(), [127, 0, 0, 1]);
+    }
+}
