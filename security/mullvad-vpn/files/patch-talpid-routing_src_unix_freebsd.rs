--- talpid-routing/src/unix/freebsd.rs.orig	2026-12-27 00:00:00 UTC
+++ talpid-routing/src/unix/freebsd.rs
@@ -0,0 +1,526 @@
+//! Route manager for FreeBSD.
+//!
+//! The default route of the system is never touched. Default routes through the tunnel are split
+//! into two halves, which take precedence over the actual default route and disappear together
+//! with the tunnel interface.
+
+use super::{DefaultRouteEvent, RouteManagerCommand, exclusion::ExclusionTable};
+use crate::{NetNode, RequiredRoute};
+use futures::{
+    StreamExt,
+    channel::mpsc::{self, UnboundedReceiver, UnboundedSender},
+};
+use ipnetwork::{IpNetwork, Ipv4Network, Ipv6Network};
+use std::{
+    collections::{HashMap, HashSet},
+    io,
+    net::{Ipv4Addr, Ipv6Addr},
+    os::fd::{AsRawFd, FromRawFd, OwnedFd},
+    process::Output,
+    time::Duration,
+};
+use tokio::{io::unix::AsyncFd, process::Command, time::Instant};
+
+const ROUTE_CMD: &str = "/sbin/route";
+
+/// How long to wait for further changes before evaluating the routing table.
+const DEBOUNCE: Duration = Duration::from_millis(200);
+
+pub type Result<T> = std::result::Result<T, Error>;
+
+/// Errors that can happen in the FreeBSD routing integration.
+#[derive(thiserror::Error, Debug)]
+pub enum Error {
+    /// Failed to open or read the routing socket
+    #[error("Failed to listen on the routing socket")]
+    RoutingSocket(#[source] io::Error),
+
+    /// Failed to run route(8)
+    #[error("Failed to run route(8)")]
+    RunRoute(#[source] io::Error),
+
+    /// Failed to add a route
+    #[error("Failed to add route to {prefix}: {stderr}")]
+    AddRoute {
+        /// Destination of the route
+        prefix: IpNetwork,
+        /// Output of route(8)
+        stderr: String,
+    },
+
+    /// Failed to run netstat(1)
+    #[error("Failed to run netstat(1)")]
+    RunNetstat(#[source] io::Error),
+
+    /// Failed to read a routing table
+    #[error("Failed to read the routing table: {0}")]
+    Netstat(String),
+
+    /// There is no default route for the address family of a required route
+    #[error("No default route")]
+    Unreachable,
+}
+
+/// The non-tunnel default route.
+#[derive(Debug, Clone, PartialEq, Eq, Hash)]
+pub struct DefaultRoute {
+    /// Address of the gateway, including the scope. `None` for interface routes.
+    pub gateway: Option<String>,
+    /// Name of the interface
+    pub interface: String,
+}
+
+/// Next hop of a route in the routing table.
+#[derive(Debug, Clone, PartialEq, Eq, Hash)]
+enum NextHop {
+    Gateway(String),
+    Interface(String),
+}
+
+impl From<&DefaultRoute> for NextHop {
+    fn from(route: &DefaultRoute) -> Self {
+        match &route.gateway {
+            Some(gateway) => NextHop::Gateway(gateway.clone()),
+            None => NextHop::Interface(route.interface.clone()),
+        }
+    }
+}
+
+pub struct RouteManagerImpl {
+    socket: AsyncFd<OwnedFd>,
+    default_v4: Option<DefaultRoute>,
+    default_v6: Option<DefaultRoute>,
+    /// Routes that should be kept in place until they are cleared.
+    required: HashSet<RequiredRoute>,
+    /// Routes that were added to the routing table.
+    applied: HashMap<IpNetwork, NextHop>,
+    listeners: Vec<UnboundedSender<DefaultRouteEvent>>,
+    /// Routes for programs that are excluded from the tunnel.
+    exclusion_table: Option<ExclusionTable>,
+}
+
+impl RouteManagerImpl {
+    pub async fn new() -> Result<Self> {
+        // Listen before reading the state, so that no change is missed.
+        let socket = open_routing_socket().map_err(Error::RoutingSocket)?;
+        let exclusion_table = ExclusionTable::new()
+            .inspect_err(|error| log::error!("Split tunneling is not available: {error}"))
+            .ok();
+        let mut manager = Self {
+            socket,
+            default_v4: get_default_route(false).await?,
+            default_v6: get_default_route(true).await?,
+            required: HashSet::new(),
+            applied: HashMap::new(),
+            listeners: vec![],
+            exclusion_table,
+        };
+        manager.sync_exclusion_table().await;
+        Ok(manager)
+    }
+
+    pub async fn run(mut self, mut commands: UnboundedReceiver<RouteManagerCommand>) {
+        let mut update_at: Option<Instant> = None;
+        loop {
+            let update = async {
+                match update_at {
+                    Some(deadline) => tokio::time::sleep_until(deadline).await,
+                    None => std::future::pending().await,
+                }
+            };
+
+            tokio::select! {
+                command = commands.next() => match command {
+                    Some(RouteManagerCommand::AddRoutes(routes, tx)) => {
+                        let _ = tx.send(self.add_routes(routes).await);
+                    }
+                    Some(RouteManagerCommand::ClearRoutes) => self.clear_routes().await,
+                    Some(RouteManagerCommand::NewDefaultRouteListener(tx)) => {
+                        let (events_tx, events_rx) = mpsc::unbounded();
+                        self.listeners.push(events_tx);
+                        let _ = tx.send(events_rx);
+                    }
+                    Some(RouteManagerCommand::GetDefaultRoutes(tx)) => {
+                        let _ = tx.send((self.default_v4.clone(), self.default_v6.clone()));
+                    }
+                    Some(RouteManagerCommand::Shutdown(tx)) => {
+                        self.clear_routes().await;
+                        let _ = tx.send(());
+                        break;
+                    }
+                    None => {
+                        self.clear_routes().await;
+                        break;
+                    }
+                },
+                changed = wait_for_change(&self.socket) => match changed {
+                    Ok(true) => {
+                        update_at.get_or_insert_with(|| Instant::now() + DEBOUNCE);
+                    }
+                    Ok(false) => (),
+                    Err(error) => {
+                        log::error!("Failed to read from the routing socket: {error}");
+                        tokio::time::sleep(DEBOUNCE).await;
+                        update_at.get_or_insert_with(Instant::now);
+                    }
+                },
+                _ = update => {
+                    update_at = None;
+                    if let Err(error) = self.update().await {
+                        log::error!("Failed to update routes: {error}");
+                    }
+                }
+            }
+        }
+    }
+
+    async fn add_routes(&mut self, routes: HashSet<RequiredRoute>) -> Result<()> {
+        // The cached default routes may lag behind by the debounce interval.
+        if routes
+            .iter()
+            .any(|route| matches!(route.node, NetNode::DefaultNode))
+        {
+            self.default_v4 = self.refresh_default(false).await?;
+            self.default_v6 = self.refresh_default(true).await?;
+        }
+
+        for route in routes {
+            let next_hop = self.next_hop(&route)?;
+            for prefix in split_default(route.prefix) {
+                if get_route(prefix).await?.as_ref() != Some(&next_hop) {
+                    replace_route(prefix, &next_hop).await?;
+                }
+                self.applied.insert(prefix, next_hop.clone());
+            }
+            self.required.insert(route);
+        }
+        Ok(())
+    }
+
+    async fn clear_routes(&mut self) {
+        self.required.clear();
+        for (prefix, next_hop) in self.applied.drain() {
+            // Routes through the tunnel are already gone if the interface was destroyed.
+            if get_route(prefix).await.ok().flatten().as_ref() == Some(&next_hop)
+                && let Err(error) = delete_route(prefix).await
+            {
+                log::warn!("Failed to delete route to {prefix}: {error}");
+            }
+        }
+    }
+
+    /// Bring the state in line with the routing table after it changed.
+    async fn update(&mut self) -> Result<()> {
+        self.default_v4 = self.refresh_default(false).await?;
+        self.default_v6 = self.refresh_default(true).await?;
+
+        for route in self.required.clone() {
+            // Without a default route, wait for the next one to appear.
+            let Ok(next_hop) = self.next_hop(&route) else {
+                continue;
+            };
+            for prefix in split_default(route.prefix) {
+                if get_route(prefix).await?.as_ref() == Some(&next_hop) {
+                    continue;
+                }
+                match replace_route(prefix, &next_hop).await {
+                    Ok(()) => {
+                        log::debug!("Restored route to {prefix}");
+                        self.applied.insert(prefix, next_hop.clone());
+                    }
+                    // Expected while the tunnel interface is being removed.
+                    Err(error) => log::debug!("{error}"),
+                }
+            }
+        }
+        self.sync_exclusion_table().await;
+        Ok(())
+    }
+
+    async fn sync_exclusion_table(&mut self) {
+        if let Some(table) = &mut self.exclusion_table
+            && let Err(error) = table.sync().await
+        {
+            log::error!("Failed to update the routes of excluded programs: {error}");
+        }
+    }
+
+    /// Read the current default route and notify the listeners if it changed.
+    async fn refresh_default(&mut self, ipv6: bool) -> Result<Option<DefaultRoute>> {
+        let current = get_default_route(ipv6).await?;
+        let previous = if ipv6 {
+            &self.default_v6
+        } else {
+            &self.default_v4
+        };
+        if current != *previous {
+            log::debug!("Default route changed from {previous:?} to {current:?}");
+            let event = match (ipv6, current.is_some()) {
+                (false, true) => DefaultRouteEvent::AddedOrChangedV4,
+                (false, false) => DefaultRouteEvent::RemovedV4,
+                (true, true) => DefaultRouteEvent::AddedOrChangedV6,
+                (true, false) => DefaultRouteEvent::RemovedV6,
+            };
+            self.listeners
+                .retain(|listener| listener.unbounded_send(event).is_ok());
+        }
+        Ok(current)
+    }
+
+    fn next_hop(&self, route: &RequiredRoute) -> Result<NextHop> {
+        match &route.node {
+            NetNode::DefaultNode => {
+                let default = if route.prefix.is_ipv6() {
+                    &self.default_v6
+                } else {
+                    &self.default_v4
+                };
+                default
+                    .as_ref()
+                    .map(NextHop::from)
+                    .ok_or(Error::Unreachable)
+            }
+            NetNode::RealNode(node) => match (node.get_address(), node.get_device()) {
+                (Some(address), _) => Ok(NextHop::Gateway(address.to_string())),
+                (None, Some(device)) => Ok(NextHop::Interface(device.to_owned())),
+                (None, None) => Err(Error::Unreachable),
+            },
+        }
+    }
+}
+
+/// Split a default route into two halves, and return any other prefix as it is.
+fn split_default(prefix: IpNetwork) -> Vec<IpNetwork> {
+    if prefix.prefix() != 0 {
+        return vec![prefix];
+    }
+    match prefix {
+        IpNetwork::V4(_) => [Ipv4Addr::new(0, 0, 0, 0), Ipv4Addr::new(128, 0, 0, 0)]
+            .into_iter()
+            .map(|ip| IpNetwork::V4(Ipv4Network::new(ip, 1).unwrap()))
+            .collect(),
+        IpNetwork::V6(_) => [
+            Ipv6Addr::UNSPECIFIED,
+            Ipv6Addr::new(0x8000, 0, 0, 0, 0, 0, 0, 0),
+        ]
+        .into_iter()
+        .map(|ip| IpNetwork::V6(Ipv6Network::new(ip, 1).unwrap()))
+        .collect(),
+    }
+}
+
+async fn run_route(args: &[&str]) -> Result<Output> {
+    Command::new(ROUTE_CMD)
+        .arg("-n")
+        .args(args)
+        .env("LC_ALL", "C")
+        .output()
+        .await
+        .map_err(Error::RunRoute)
+}
+
+const fn family_flag(ipv6: bool) -> &'static str {
+    if ipv6 { "-inet6" } else { "-inet" }
+}
+
+async fn replace_route(prefix: IpNetwork, next_hop: &NextHop) -> Result<()> {
+    let family = family_flag(prefix.is_ipv6());
+    let destination = prefix.to_string();
+    let mut args = vec!["add", family, "-net", &destination];
+    match next_hop {
+        NextHop::Gateway(gateway) => args.push(gateway),
+        NextHop::Interface(interface) => args.extend(["-interface", interface]),
+    }
+
+    let output = run_route(&args).await?;
+    if output.status.success() {
+        return Ok(());
+    }
+
+    // The route exists already, for example because the default gateway changed.
+    delete_route(prefix).await?;
+    let output = run_route(&args).await?;
+    if output.status.success() {
+        return Ok(());
+    }
+    Err(Error::AddRoute {
+        prefix,
+        stderr: String::from_utf8_lossy(&output.stderr).trim().to_owned(),
+    })
+}
+
+async fn delete_route(prefix: IpNetwork) -> Result<()> {
+    let family = family_flag(prefix.is_ipv6());
+    run_route(&["delete", family, "-net", &prefix.to_string()])
+        .await
+        .map(drop)
+}
+
+/// Look up the route for exactly this prefix.
+async fn lookup(prefix: IpNetwork) -> Result<Option<DefaultRoute>> {
+    let family = family_flag(prefix.is_ipv6());
+    let output = run_route(&["get", family, "-net", &prefix.to_string()]).await?;
+    if !output.status.success() {
+        return Ok(None);
+    }
+    Ok(parse_route(&String::from_utf8_lossy(&output.stdout)))
+}
+
+async fn get_route(prefix: IpNetwork) -> Result<Option<NextHop>> {
+    Ok(lookup(prefix).await?.as_ref().map(NextHop::from))
+}
+
+async fn get_default_route(ipv6: bool) -> Result<Option<DefaultRoute>> {
+    let prefix = if ipv6 {
+        IpNetwork::V6(Ipv6Network::new(Ipv6Addr::UNSPECIFIED, 0).unwrap())
+    } else {
+        IpNetwork::V4(Ipv4Network::new(Ipv4Addr::UNSPECIFIED, 0).unwrap())
+    };
+    lookup(prefix).await
+}
+
+/// Parse the output of `route get`.
+fn parse_route(output: &str) -> Option<DefaultRoute> {
+    let field = |name: &str| {
+        output.lines().find_map(|line| {
+            let (key, value) = line.split_once(':')?;
+            (key.trim() == name).then(|| value.trim().to_owned())
+        })
+    };
+    // Reject routes and black holes do not provide connectivity.
+    let flags = field("flags")?;
+    if flags.contains("REJECT") || flags.contains("BLACKHOLE") {
+        return None;
+    }
+    Some(DefaultRoute {
+        gateway: field("gateway"),
+        interface: field("interface")?,
+    })
+}
+
+fn open_routing_socket() -> io::Result<AsyncFd<OwnedFd>> {
+    // SAFETY: No pointers are passed.
+    let fd = unsafe {
+        libc::socket(
+            libc::PF_ROUTE,
+            libc::SOCK_RAW | libc::SOCK_NONBLOCK | libc::SOCK_CLOEXEC,
+            0,
+        )
+    };
+    if fd < 0 {
+        return Err(io::Error::last_os_error());
+    }
+    // SAFETY: `fd` is a valid descriptor which is not owned by anything else.
+    AsyncFd::new(unsafe { OwnedFd::from_raw_fd(fd) })
+}
+
+/// Read one message, and return whether it announces a relevant change.
+async fn wait_for_change(socket: &AsyncFd<OwnedFd>) -> io::Result<bool> {
+    let mut buffer = [0u8; 2048];
+    loop {
+        let mut guard = socket.readable().await?;
+        let result = guard.try_io(|fd| {
+            // SAFETY: `buffer` is valid for writes of its length.
+            let read =
+                unsafe { libc::read(fd.as_raw_fd(), buffer.as_mut_ptr().cast(), buffer.len()) };
+            usize::try_from(read).map_err(|_| io::Error::last_os_error())
+        });
+        match result {
+            Ok(Ok(read)) => return Ok(is_relevant(&buffer[..read])),
+            // Messages were dropped.
+            Ok(Err(error)) if error.raw_os_error() == Some(libc::ENOBUFS) => return Ok(true),
+            Ok(Err(error)) if error.kind() == io::ErrorKind::Interrupted => (),
+            Ok(Err(error)) => return Err(error),
+            Err(_would_block) => (),
+        }
+    }
+}
+
+/// Return whether a routing message can affect the default route or the routes of the manager.
+fn is_relevant(message: &[u8]) -> bool {
+    // See `struct rt_msghdr` in route(4). The type is at the same offset in all messages.
+    const TYPE_OFFSET: usize = 3;
+    const FLAGS_OFFSET: usize = 8;
+
+    let Some(message_type) = message.get(TYPE_OFFSET) else {
+        return false;
+    };
+    match i32::from(*message_type) {
+        libc::RTM_ADD | libc::RTM_DELETE | libc::RTM_CHANGE => {
+            let flags = message
+                .get(FLAGS_OFFSET..FLAGS_OFFSET + 4)
+                .and_then(|bytes| bytes.try_into().ok())
+                .map(i32::from_ne_bytes)
+                .unwrap_or(0);
+            // Ignore updates of the ARP and NDP tables.
+            flags & libc::RTF_LLDATA == 0
+        }
+        libc::RTM_IFINFO | libc::RTM_NEWADDR | libc::RTM_DELADDR | libc::RTM_IFANNOUNCE => true,
+        // Notably, this includes replies to RTM_GET.
+        _ => false,
+    }
+}
+
+#[cfg(test)]
+mod test {
+    use super::*;
+
+    #[test]
+    fn parse_gateway_route() {
+        let output = "   route to: 0.0.0.0\ndestination: 0.0.0.0\n       mask: 0.0.0.0\n    \
+                      gateway: 192.0.2.1\n        fib: 0\n  interface: em0\n      \
+                      flags: <UP,GATEWAY,DONE,STATIC>\n";
+        assert_eq!(
+            parse_route(output),
+            Some(DefaultRoute {
+                gateway: Some("192.0.2.1".to_owned()),
+                interface: "em0".to_owned(),
+            })
+        );
+    }
+
+    #[test]
+    fn parse_scoped_gateway() {
+        let output = "destination: ::\n    gateway: fe80::1%em0\n  interface: em0\n      \
+                      flags: <UP,GATEWAY,DONE,STATIC>\n";
+        assert_eq!(
+            parse_route(output).unwrap().gateway.as_deref(),
+            Some("fe80::1%em0")
+        );
+    }
+
+    #[test]
+    fn ignore_reject_route() {
+        let output = "destination: ::\n    gateway: ::1\n  interface: lo0\n      \
+                      flags: <UP,GATEWAY,REJECT,DONE,STATIC>\n";
+        assert_eq!(parse_route(output), None);
+    }
+
+    #[test]
+    fn split_only_default_routes() {
+        let split = |prefix: &str| {
+            split_default(prefix.parse().unwrap())
+                .iter()
+                .map(ToString::to_string)
+                .collect::<Vec<_>>()
+        };
+        assert_eq!(split("0.0.0.0/0"), ["0.0.0.0/1", "128.0.0.0/1"]);
+        assert_eq!(split("::/0"), ["::/1", "8000::/1"]);
+        assert_eq!(split("10.64.0.1/32"), ["10.64.0.1/32"]);
+    }
+
+    #[test]
+    fn ignore_lookups_and_neighbors() {
+        let message = |message_type: i32, flags: i32| {
+            let mut message = vec![0u8; 92];
+            message[3] = message_type as u8;
+            message[8..12].copy_from_slice(&flags.to_ne_bytes());
+            message
+        };
+        assert!(is_relevant(&message(libc::RTM_ADD, 0)));
+        assert!(is_relevant(&message(libc::RTM_IFANNOUNCE, 0)));
+        assert!(!is_relevant(&message(libc::RTM_ADD, libc::RTF_LLDATA)));
+        assert!(!is_relevant(&message(libc::RTM_GET, 0)));
+        assert!(!is_relevant(&[]));
+    }
+}
