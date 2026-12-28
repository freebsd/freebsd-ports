--- talpid-core/src/firewall/freebsd.rs.orig	2026-12-27 00:00:00 UTC
+++ talpid-core/src/firewall/freebsd.rs
@@ -0,0 +1,987 @@
+//! Firewall for FreeBSD, using pf(4).
+//!
+//! All rules are kept in an anchor. The anchor is evaluated before any other filter rule of the
+//! main ruleset, and all of its rules are `quick`, so filter rules of the user cannot weaken it.
+//! The rules of the user are otherwise left as they are.
+//!
+//! Loading a new main ruleset, for instance with `service pf reload`, drops the reference to the
+//! anchor unless it is part of pf.conf(5). While a policy is active, a thread checks for this and
+//! restores the policy.
+
+use super::{FirewallArguments, FirewallPolicy, InitialFirewallState};
+use std::{
+    env,
+    fmt::Write as _,
+    fs,
+    io::{self, Write as _},
+    net::{IpAddr, SocketAddr},
+    process::{Command, Output, Stdio},
+    sync::{Arc, Mutex, MutexGuard, Weak},
+    thread,
+    time::Duration,
+};
+use talpid_routing::exclusion;
+use talpid_tunnel::TunnelMetadata;
+use talpid_types::net::{
+    ALLOWED_LAN_MULTICAST_NETS, ALLOWED_LAN_NETS, AllowedEndpoint, AllowedTunnelTraffic, Endpoint,
+    TransportProtocol,
+};
+
+const PFCTL_CMD: &str = "/sbin/pfctl";
+const KLDLOAD_CMD: &str = "/sbin/kldload";
+
+const ANCHOR_NAME: &str = "mullvad";
+
+/// Exists while pf(4) is enabled by this program, so that it can be disabled again even if the
+/// program did not exit properly. The directory is cleared when the system starts.
+const ENABLED_MARKER: &str = "/var/run/mullvad-vpn-pf-enabled";
+
+/// Exists while the main ruleset contains an anchor that was added by this program.
+const ANCHOR_MARKER: &str = "/var/run/mullvad-vpn-pf-anchor";
+
+/// Exists while the filter rules of the user are replaced by the anchor.
+const REPLACED_MARKER: &str = "/var/run/mullvad-vpn-pf-replaced";
+
+const PF_CONF_PATH: &str = "/etc/pf.conf";
+
+/// How often to check that the policy is still in place.
+const CHECK_INTERVAL: Duration = Duration::from_secs(1);
+
+type Result<T> = std::result::Result<T, Error>;
+
+/// Errors that can happen when interacting with pf(4)
+#[derive(thiserror::Error, Debug)]
+pub enum Error {
+    /// Failed to run a command
+    #[error("Failed to run {0}")]
+    Run(&'static str, #[source] io::Error),
+
+    /// pfctl(8) reported an error
+    #[error("pfctl {args} failed: {stderr}")]
+    Pfctl {
+        /// Arguments of the command
+        args: String,
+        /// Output of the command
+        stderr: String,
+    },
+
+    /// Failed to start the thread that monitors the policy
+    #[error("Failed to start the firewall monitor")]
+    StartMonitor(#[source] io::Error),
+}
+
+pub struct Firewall {
+    state: Arc<Mutex<State>>,
+}
+
+#[derive(Default)]
+struct State {
+    /// The policy that is enforced, if any.
+    active: Option<ActivePolicy>,
+    logging: RuleLogging,
+}
+
+struct ActivePolicy {
+    policy: FirewallPolicy,
+    /// The rules as reported by pfctl(8) after loading them.
+    loaded_rules: String,
+}
+
+impl Firewall {
+    pub fn from_args(args: FirewallArguments) -> Result<Self> {
+        let mut firewall = Self::new()?;
+        if let InitialFirewallState::Blocked(allowed_endpoint) = args.initial_state {
+            firewall.apply_policy(FirewallPolicy::Blocked {
+                allow_lan: args.allow_lan,
+                allowed_endpoint: Some(allowed_endpoint),
+            })?;
+        }
+        Ok(firewall)
+    }
+
+    pub fn new() -> Result<Self> {
+        // This is a no-op if pf is part of the kernel, or already loaded.
+        let output = Command::new(KLDLOAD_CMD)
+            .args(["-n", "pf"])
+            .output()
+            .map_err(|error| Error::Run(KLDLOAD_CMD, error))?;
+        if !output.status.success() {
+            log::warn!(
+                "Failed to load the pf module: {}",
+                String::from_utf8_lossy(&output.stderr).trim()
+            );
+        }
+
+        let state = Arc::new(Mutex::new(State {
+            logging: RuleLogging::from_env(),
+            ..State::default()
+        }));
+        let weak_state = Arc::downgrade(&state);
+        thread::Builder::new()
+            .name("pf-monitor".to_owned())
+            .spawn(move || monitor(&weak_state))
+            .map_err(Error::StartMonitor)?;
+        Ok(Firewall { state })
+    }
+
+    pub fn apply_policy(&mut self, policy: FirewallPolicy) -> Result<()> {
+        lock(&self.state).apply(policy)
+    }
+
+    pub fn reset_policy(&mut self) -> Result<()> {
+        lock(&self.state).reset()
+    }
+}
+
+fn lock(state: &Mutex<State>) -> MutexGuard<'_, State> {
+    state
+        .lock()
+        .unwrap_or_else(|poisoned| poisoned.into_inner())
+}
+
+/// Restore the policy whenever something else interferes with it.
+fn monitor(state: &Weak<Mutex<State>>) {
+    loop {
+        thread::sleep(CHECK_INTERVAL);
+        let Some(state) = state.upgrade() else {
+            break;
+        };
+        let mut state = lock(&state);
+        let Some(active) = &state.active else {
+            continue;
+        };
+        match is_enforced(&active.loaded_rules) {
+            Ok(true) => (),
+            Ok(false) => {
+                log::warn!("The firewall was changed by another program, restoring the policy");
+                let policy = active.policy.clone();
+                if let Err(error) = state.apply(policy) {
+                    log::error!("Failed to restore the firewall policy: {error}");
+                }
+            }
+            Err(error) => log::error!("Failed to check the firewall policy: {error}"),
+        }
+    }
+}
+
+fn is_enforced(expected_rules: &str) -> Result<bool> {
+    Ok(is_enabled()?
+        && is_anchor_first(&pfctl(&["-sr"], None)?)
+        && pfctl(&["-a", ANCHOR_NAME, "-sr"], None)? == expected_rules)
+}
+
+impl State {
+    fn apply(&mut self, policy: FirewallPolicy) -> Result<()> {
+        let rules = build_rules(&policy, exclusion::group_id(), self.logging);
+        // Load the rules before they are referenced and before pf is enabled, so that there is no
+        // intermediate state in which only a part of the policy is in place.
+        pfctl(&["-a", ANCHOR_NAME, "-f", "-"], Some(&rules))?;
+        let loaded_rules = pfctl(&["-a", ANCHOR_NAME, "-sr"], None)?;
+        add_anchor()?;
+
+        if !is_enabled()? {
+            set_marker(ENABLED_MARKER);
+            pfctl(&["-e"], None)?;
+        }
+
+        if self.active.is_none() {
+            warn_about_skipped_interfaces();
+        }
+        if let Err(error) = flush_states(&policy) {
+            log::error!("Failed to clear pf states: {error}");
+        }
+        self.active = Some(ActivePolicy {
+            policy,
+            loaded_rules,
+        });
+        Ok(())
+    }
+
+    fn reset(&mut self) -> Result<()> {
+        self.active = None;
+
+        // Always run all of the steps, and return the first error.
+        let remove_rules = pfctl(&["-a", ANCHOR_NAME, "-F", "rules"], None).map(drop);
+        let remove_anchor = remove_anchor();
+        let disable = disable_pf();
+        remove_rules.and(remove_anchor).and(disable)
+    }
+}
+
+/// Load the main ruleset with the anchor in front of the other filter rules.
+fn add_anchor() -> Result<()> {
+    let rules = pfctl(&["-sr"], None)?;
+    if is_anchor_first(&rules) {
+        return Ok(());
+    }
+    if !rules.lines().any(is_anchor_rule) {
+        set_marker(ANCHOR_MARKER);
+    }
+    if let Err(error) = load_filter_rules(&with_anchor(&rules)) {
+        // Blocking traffic is more important than keeping the rules of the user.
+        log::error!("Replacing the filter rules, since they cannot be extended: {error}");
+        set_marker(REPLACED_MARKER);
+        load_filter_rules(&with_anchor(""))?;
+    }
+    Ok(())
+}
+
+/// Atomically replace the filter rules of the main ruleset, but nothing else. The rules are loaded
+/// without optimizations, since these may depend on tables.
+fn load_filter_rules(rules: &str) -> Result<()> {
+    pfctl(&["-o", "none", "-R", "-f", "-"], Some(rules)).map(drop)
+}
+
+fn remove_anchor() -> Result<()> {
+    let added = take_marker(ANCHOR_MARKER);
+    if take_marker(REPLACED_MARKER) {
+        log::info!("Loading the rules of the user again");
+        return pfctl(&["-f", PF_CONF_PATH], None).map(drop);
+    }
+    if added {
+        let rules = pfctl(&["-sr"], None)?;
+        load_filter_rules(&without_anchor(&rules))?;
+    }
+    Ok(())
+}
+
+/// Disable pf(4) if it was enabled by this program, unless it is used otherwise by now.
+fn disable_pf() -> Result<()> {
+    if !take_marker(ENABLED_MARKER) {
+        return Ok(());
+    }
+    let is_used =
+        !pfctl(&["-sr"], None)?.trim().is_empty() || !pfctl(&["-sn"], None)?.trim().is_empty();
+    if is_used {
+        log::info!("Leaving pf enabled, since other rules are loaded");
+        return Ok(());
+    }
+    pfctl(&["-d"], None).map(drop)
+}
+
+fn set_marker(path: &str) {
+    if let Err(error) = fs::write(path, "") {
+        log::warn!("Failed to create {path}: {error}");
+    }
+}
+
+/// Remove a marker, and return whether it existed.
+fn take_marker(path: &str) -> bool {
+    fs::remove_file(path).is_ok()
+}
+
+/// Run pfctl(8) and return its output.
+fn pfctl(args: &[&str], input: Option<&str>) -> Result<String> {
+    let output = run_pfctl(args, input).map_err(|error| Error::Run(PFCTL_CMD, error))?;
+    if !output.status.success() {
+        return Err(Error::Pfctl {
+            args: args.join(" "),
+            stderr: String::from_utf8_lossy(&output.stderr).trim().to_owned(),
+        });
+    }
+    Ok(String::from_utf8_lossy(&output.stdout).into_owned())
+}
+
+fn run_pfctl(args: &[&str], input: Option<&str>) -> io::Result<Output> {
+    let mut child = Command::new(PFCTL_CMD)
+        .args(args)
+        .stdin(if input.is_some() {
+            Stdio::piped()
+        } else {
+            Stdio::null()
+        })
+        .stdout(Stdio::piped())
+        .stderr(Stdio::piped())
+        .spawn()?;
+    if let (Some(input), Some(mut stdin)) = (input, child.stdin.take()) {
+        stdin.write_all(input.as_bytes())?;
+    }
+    child.wait_with_output()
+}
+
+fn is_enabled() -> Result<bool> {
+    Ok(pfctl(&["-si"], None)?
+        .lines()
+        .any(|line| line.starts_with("Status: Enabled")))
+}
+
+/// Normalization rules are listed together with the filter rules, but have to precede them.
+fn is_scrub_rule(rule: &str) -> bool {
+    rule.starts_with("scrub") || rule.starts_with("no scrub")
+}
+
+fn is_anchor_rule(rule: &str) -> bool {
+    rule.trim_end() == format!("anchor \"{ANCHOR_NAME}\" all")
+}
+
+fn is_anchor_first(rules: &str) -> bool {
+    rules
+        .lines()
+        .find(|rule| !is_scrub_rule(rule))
+        .is_some_and(is_anchor_rule)
+}
+
+fn without_anchor(rules: &str) -> String {
+    rules
+        .lines()
+        .filter(|rule| !is_anchor_rule(rule))
+        .fold(String::new(), |rules, rule| rules + rule + "\n")
+}
+
+fn with_anchor(rules: &str) -> String {
+    let rules = without_anchor(rules);
+    let (scrub, filter): (Vec<_>, Vec<_>) = rules.lines().partition(|rule| is_scrub_rule(rule));
+    let anchor = format!("anchor \"{ANCHOR_NAME}\" all");
+    scrub
+        .into_iter()
+        .chain([anchor.as_str()])
+        .chain(filter)
+        .fold(String::new(), |rules, rule| rules + rule + "\n")
+}
+
+/// No rule applies to interfaces with `set skip`.
+fn warn_about_skipped_interfaces() {
+    let Ok(interfaces) = pfctl(&["-vsI"], None) else {
+        return;
+    };
+    for interface in interfaces.lines().filter_map(|l| l.strip_suffix(" (skip)")) {
+        if !interface.starts_with("lo") {
+            log::warn!("pf is configured to skip {interface}, its traffic will NOT be blocked");
+        }
+    }
+}
+
+/// Controls which rules log to pflog0. Useful for debugging the rules.
+#[derive(Debug, Default, Clone, Copy, PartialEq)]
+enum RuleLogging {
+    #[default]
+    None,
+    Pass,
+    Drop,
+    All,
+}
+
+impl RuleLogging {
+    fn from_env() -> Self {
+        match env::var("TALPID_FIREWALL_DEBUG").as_deref() {
+            Ok("pass") => RuleLogging::Pass,
+            Ok("drop") => RuleLogging::Drop,
+            Ok("all") => RuleLogging::All,
+            _ => RuleLogging::None,
+        }
+    }
+}
+
+struct Rules {
+    text: String,
+    pass_log: &'static str,
+    drop_log: &'static str,
+}
+
+impl Rules {
+    fn new(logging: RuleLogging) -> Self {
+        let log = |enabled| if enabled { " log (all)" } else { "" };
+        Rules {
+            text: String::new(),
+            pass_log: log(matches!(logging, RuleLogging::Pass | RuleLogging::All)),
+            drop_log: log(matches!(logging, RuleLogging::Drop | RuleLogging::All)),
+        }
+    }
+
+    fn pass(&mut self, direction: &str, rule: &str) {
+        self.push("pass", direction, self.pass_log, rule);
+    }
+
+    fn reject_out(&mut self, rule: &str) {
+        self.push("block return", "out", self.drop_log, rule);
+    }
+
+    fn drop_all(&mut self) {
+        self.push("block drop", "", self.drop_log, "all");
+    }
+
+    fn push(&mut self, action: &str, direction: &str, log: &str, rule: &str) {
+        let separator = if direction.is_empty() { "" } else { " " };
+        writeln!(
+            self.text,
+            "{action}{separator}{direction}{log} quick {rule}"
+        )
+        .expect("writing to a string cannot fail");
+    }
+}
+
+const fn protocol(protocol: TransportProtocol) -> &'static str {
+    match protocol {
+        TransportProtocol::Udp => "udp",
+        TransportProtocol::Tcp => "tcp",
+    }
+}
+
+const fn family(ip: IpAddr) -> &'static str {
+    if ip.is_ipv6() { "inet6" } else { "inet" }
+}
+
+/// Match packets to an endpoint.
+fn to_endpoint(endpoint: &Endpoint) -> String {
+    let ip = endpoint.address.ip();
+    format!(
+        "{} proto {} to {ip} port {}",
+        family(ip),
+        protocol(endpoint.protocol),
+        endpoint.address.port()
+    )
+}
+
+/// Return the rules for the given policy, in the syntax of pf.conf(5).
+/// Programs of `excluded_group` are not affected by the policy.
+fn build_rules(
+    policy: &FirewallPolicy,
+    excluded_group: Option<u32>,
+    logging: RuleLogging,
+) -> String {
+    let mut rules = Rules::new(logging);
+
+    rules.pass("", "on lo0 all no state");
+    allow_dhcp_client(&mut rules);
+    allow_ndp(&mut rules);
+    if let Some(group) = excluded_group {
+        allow_excluded_programs(&mut rules, group, policy.tunnel());
+    }
+
+    match policy {
+        FirewallPolicy::Connecting {
+            peer_endpoints,
+            tunnel,
+            allow_lan,
+            allowed_endpoint,
+            allowed_tunnel_traffic,
+        } => {
+            for peer in peer_endpoints {
+                allow_endpoint(&mut rules, peer);
+            }
+            allow_endpoint(&mut rules, allowed_endpoint);
+
+            // Important to block DNS after allow relay rule (so the relay can operate
+            // over port 53) but before allow LAN (so DNS does not leak to the LAN)
+            block_dns(&mut rules);
+
+            if let Some(tunnel) = tunnel {
+                allow_tunnel(&mut rules, tunnel, allowed_tunnel_traffic);
+            }
+            if *allow_lan {
+                allow_lan_traffic(&mut rules);
+            }
+        }
+        FirewallPolicy::Connected {
+            peer_endpoints,
+            tunnel,
+            allow_lan,
+            dns_config,
+        } => {
+            for server in dns_config.tunnel_config() {
+                let family = family(*server);
+                rules.pass(
+                    "out",
+                    &format!(
+                        "on {} {family} proto {{ tcp udp }} to {server} port 53 keep state",
+                        tunnel.interface
+                    ),
+                );
+            }
+            for server in dns_config.non_tunnel_config() {
+                let family = family(*server);
+                rules.reject_out(&format!(
+                    "on {} {family} proto {{ tcp udp }} to {server} port 53",
+                    tunnel.interface
+                ));
+                rules.pass(
+                    "out",
+                    &format!("{family} proto {{ tcp udp }} to {server} port 53 keep state"),
+                );
+            }
+
+            for peer in peer_endpoints {
+                allow_endpoint(&mut rules, peer);
+            }
+
+            // Important to block DNS *before* we allow the tunnel and allow LAN. So DNS
+            // can't leak to the wrong IPs in the tunnel or on the LAN.
+            block_dns(&mut rules);
+
+            if *allow_lan {
+                allow_lan_traffic(&mut rules);
+            }
+            allow_tunnel(&mut rules, tunnel, &AllowedTunnelTraffic::All);
+        }
+        FirewallPolicy::Blocked {
+            allow_lan,
+            allowed_endpoint,
+        } => {
+            if let Some(allowed_endpoint) = allowed_endpoint {
+                allow_endpoint(&mut rules, allowed_endpoint);
+            }
+            if *allow_lan {
+                block_dns(&mut rules);
+                allow_lan_traffic(&mut rules);
+            }
+        }
+        FirewallPolicy::Disconnecting { allow_lan } => {
+            if *allow_lan {
+                block_dns(&mut rules);
+                allow_lan_traffic(&mut rules);
+            }
+        }
+    }
+
+    rules.reject_out("all");
+    rules.drop_all();
+    rules.text
+}
+
+fn allow_endpoint(rules: &mut Rules, endpoint: &AllowedEndpoint) {
+    let user = if endpoint.clients.allow_all() {
+        String::new()
+    } else {
+        format!(" user {}", super::ROOT_UID)
+    };
+    rules.pass(
+        "out",
+        &format!("{}{user} keep state", to_endpoint(&endpoint.endpoint)),
+    );
+}
+
+/// Allow programs that are excluded from the tunnel to bypass it. Within the tunnel, they are
+/// subject to the same rules as other programs, since they use its DNS server.
+fn allow_excluded_programs(rules: &mut Rules, group: u32, tunnel: Option<&TunnelMetadata>) {
+    let interface = tunnel.map_or(String::new(), |tunnel| {
+        format!("on ! {} ", tunnel.interface)
+    });
+    rules.pass(
+        "out",
+        &format!("{interface}proto udp all group {group} keep state"),
+    );
+    // TCP is stateless, so that connections survive when another policy is applied. Packets without
+    // ACK are not allowed in, since excluded programs should not be exposed to new connections.
+    rules.pass(
+        "out",
+        &format!("{interface}proto tcp all group {group} no state"),
+    );
+    rules.pass(
+        "in",
+        &format!("{interface}proto tcp all flags A/A group {group} no state"),
+    );
+    // Without states, path MTU discovery has to be allowed explicitly.
+    rules.pass(
+        "in",
+        "inet proto icmp all icmp-type unreach code needfrag no state",
+    );
+    rules.pass("in", "inet6 proto icmp6 all icmp6-type toobig no state");
+}
+
+fn block_dns(rules: &mut Rules) {
+    rules.reject_out("proto { tcp udp } to any port 53");
+}
+
+fn allow_tunnel(rules: &mut Rules, tunnel: &TunnelMetadata, traffic: &AllowedTunnelTraffic) {
+    let interface = &tunnel.interface;
+    let mut allow = |endpoint: &Endpoint| {
+        rules.pass(
+            "",
+            &format!("on {interface} {} keep state", to_endpoint(endpoint)),
+        );
+    };
+    match traffic {
+        AllowedTunnelTraffic::None => (),
+        AllowedTunnelTraffic::One(endpoint) => allow(endpoint),
+        AllowedTunnelTraffic::Two(endpoint1, endpoint2) => {
+            allow(endpoint1);
+            allow(endpoint2);
+        }
+        AllowedTunnelTraffic::All => {
+            // Stateless, so that connections survive when the tunnel is reestablished.
+            rules.pass("", &format!("on {interface} all no state"));
+        }
+    }
+}
+
+fn allow_lan_traffic(rules: &mut Rules) {
+    // Stateless, so that existing connections are not interrupted when the policy is applied.
+    for net in ALLOWED_LAN_NETS {
+        rules.pass("out", &format!("to {net} no state"));
+        rules.pass("in", &format!("from {net} no state"));
+    }
+    for net in ALLOWED_LAN_MULTICAST_NETS {
+        rules.pass("out", &format!("to {net} no state"));
+    }
+
+    // Allow running a DHCP server
+    let (server, client) = (super::DHCPV4_SERVER_PORT, super::DHCPV4_CLIENT_PORT);
+    rules.pass(
+        "out",
+        &format!("inet proto udp from any port {server} to any port {client} no state"),
+    );
+    rules.pass(
+        "in",
+        &format!("inet proto udp from any port {client} to 255.255.255.255 port {server} no state"),
+    );
+}
+
+fn allow_dhcp_client(rules: &mut Rules) {
+    let (server, client) = (super::DHCPV4_SERVER_PORT, super::DHCPV4_CLIENT_PORT);
+    rules.pass(
+        "out",
+        &format!("inet proto udp from any port {client} to 255.255.255.255 port {server} no state"),
+    );
+    rules.pass(
+        "in",
+        &format!("inet proto udp from any port {server} to any port {client} no state"),
+    );
+
+    let link_local = super::IPV6_LINK_LOCAL;
+    let (server, client) = (super::DHCPV6_SERVER_PORT, super::DHCPV6_CLIENT_PORT);
+    for address in super::DHCPV6_SERVER_ADDRS {
+        rules.pass(
+            "out",
+            &format!(
+                "inet6 proto udp from {link_local} port {client} to {address} port {server} \
+                 no state"
+            ),
+        );
+    }
+    rules.pass(
+        "in",
+        &format!(
+            "inet6 proto udp from {link_local} port {server} to {link_local} port {client} \
+             no state"
+        ),
+    );
+}
+
+fn allow_ndp(rules: &mut Rules) {
+    let link_local = super::IPV6_LINK_LOCAL;
+    let routers = super::ROUTER_SOLICITATION_OUT_DST_ADDR;
+    let solicited_node = super::SOLICITED_NODE_MULTICAST;
+    let mut allow = |direction: &str, addresses: String, icmp6_type: &str| {
+        rules.pass(
+            direction,
+            &format!("inet6 proto icmp6 {addresses} icmp6-type {icmp6_type} no state"),
+        );
+    };
+    allow("out", format!("to {routers}"), "routersol");
+    allow("in", format!("from {link_local}"), "routeradv");
+    allow("in", format!("from {link_local}"), "redir");
+    allow("out", format!("to {solicited_node}"), "neighbrsol");
+    allow("out", format!("to {link_local}"), "neighbrsol");
+    allow("in", format!("from {link_local}"), "neighbrsol");
+    allow("out", format!("to {link_local}"), "neighbradv");
+    allow("in", "all".to_owned(), "neighbradv");
+}
+
+/// A connection that is tracked by pf.
+#[derive(Debug, PartialEq)]
+struct PfState {
+    /// Identifier for `pfctl -k id`
+    id: String,
+    protocol: String,
+    local: SocketAddr,
+    remote: SocketAddr,
+}
+
+/// Clear connections that were approved by a previous policy, but are not allowed any longer.
+/// Otherwise, pf would keep passing their packets without evaluating the rules.
+fn flush_states(policy: &FirewallPolicy) -> Result<()> {
+    let states = parse_states(&pfctl(&["-ss", "-vv"], None)?);
+    for state in states
+        .iter()
+        .filter(|state| should_delete_state(policy, state))
+    {
+        // The state may have expired in the meantime.
+        if let Err(error) = pfctl(&["-k", "id", "-k", &state.id], None) {
+            log::warn!("Failed to delete pf state: {error}");
+        }
+    }
+    Ok(())
+}
+
+/// Clearing the connection to the VPN server interrupts the ephemeral key exchange, so keep it, as
+/// well as connections within the tunnel that are still allowed.
+fn should_delete_state(policy: &FirewallPolicy, state: &PfState) -> bool {
+    let is_endpoint = |endpoint: &Endpoint| {
+        endpoint.address == state.remote && protocol(endpoint.protocol) == state.protocol
+    };
+
+    if state.local.ip().is_loopback() || state.remote.ip().is_loopback() {
+        return false;
+    }
+    if policy.allow_lan()
+        // DNS to the LAN is blocked, even if other traffic is allowed.
+        && state.remote.port() != 53
+        && ALLOWED_LAN_NETS
+            .iter()
+            .chain(ALLOWED_LAN_MULTICAST_NETS.iter())
+            .any(|net| net.contains(state.remote.ip()))
+    {
+        return false;
+    }
+    if policy
+        .allowed_endpoint()
+        .is_some_and(|allowed| is_endpoint(&allowed.endpoint))
+        || policy
+            .peer_endpoints()
+            .is_some_and(|peers| peers.iter().any(|peer| is_endpoint(&peer.endpoint)))
+    {
+        return false;
+    }
+
+    let is_tunnel_state = policy
+        .tunnel()
+        .is_some_and(|tunnel| tunnel.ips.contains(&state.local.ip()));
+    if !is_tunnel_state {
+        return true;
+    }
+    match policy.allowed_tunnel_traffic() {
+        AllowedTunnelTraffic::None => true,
+        AllowedTunnelTraffic::All => false,
+        AllowedTunnelTraffic::One(endpoint) => !is_endpoint(endpoint),
+        AllowedTunnelTraffic::Two(endpoint1, endpoint2) => {
+            !is_endpoint(endpoint1) && !is_endpoint(endpoint2)
+        }
+    }
+}
+
+/// Parse the output of `pfctl -ss -vv`.
+///
+/// ```text
+/// all tcp 192.0.2.1:22 <- 192.0.2.7:50123       ESTABLISHED:ESTABLISHED
+///    age 00:01:02, expires in 24:00:00, 10:10 pkts, 1000:1000 bytes, rule 1
+///    id: 3049306b00000000 creatorid: 7b0731b8
+/// ```
+fn parse_states(output: &str) -> Vec<PfState> {
+    let mut states = vec![];
+    let mut connection = None;
+    for line in output.lines() {
+        if !line.starts_with(char::is_whitespace) {
+            connection = parse_connection(line);
+            continue;
+        }
+        let mut words = line.split_whitespace();
+        if words.next() != Some("id:") {
+            continue;
+        }
+        let (Some(id), Some("creatorid:"), Some(creator_id)) =
+            (words.next(), words.next(), words.next())
+        else {
+            continue;
+        };
+        if let Some((protocol, local, remote)) = connection.take() {
+            states.push(PfState {
+                id: format!("{id}/{creator_id}"),
+                protocol,
+                local,
+                remote,
+            });
+        }
+    }
+    states
+}
+
+fn parse_connection(line: &str) -> Option<(String, SocketAddr, SocketAddr)> {
+    let mut words = line
+        .split_whitespace()
+        // Addresses before or after translation
+        .filter(|word| !word.starts_with('('));
+    let _interface = words.next()?;
+    let protocol = words.next()?.to_owned();
+    let local = parse_address(words.next()?)?;
+    // The local address is always listed first.
+    let ("->" | "<-") = words.next()? else {
+        return None;
+    };
+    let remote = parse_address(words.next()?)?;
+    Some((protocol, local, remote))
+}
+
+/// Parse `192.0.2.1:22`, `2001:db8::1[22]`, or an address without a port.
+fn parse_address(address: &str) -> Option<SocketAddr> {
+    let (ip, port) = if let Some((ip, port)) = address.split_once('[') {
+        (ip, port.strip_suffix(']')?)
+    } else if let Ok(ip) = address.parse::<IpAddr>() {
+        return Some(SocketAddr::new(ip, 0));
+    } else {
+        address.rsplit_once(':')?
+    };
+    // Remove the scope of link-local addresses
+    let ip = ip.split_once('%').map_or(ip, |(ip, _scope)| ip);
+    Some(SocketAddr::new(ip.parse().ok()?, port.parse().ok()?))
+}
+
+#[cfg(test)]
+mod test {
+    use super::*;
+    use talpid_dns::DnsConfig;
+    use talpid_types::net::AllowedClients;
+
+    const USER_RULES: &str = "scrub in all fragment reassemble\n\
+                              anchor \"f2b/*\" all\n\
+                              pass in quick on em0 proto tcp from any to any port = ssh\n";
+
+    fn endpoint(address: &str, protocol: TransportProtocol) -> Endpoint {
+        Endpoint {
+            address: address.parse().unwrap(),
+            protocol,
+        }
+    }
+
+    fn relay() -> AllowedEndpoint {
+        AllowedEndpoint {
+            endpoint: endpoint("192.0.2.10:51820", TransportProtocol::Udp),
+            clients: AllowedClients::Root,
+        }
+    }
+
+    fn connected(allow_lan: bool) -> FirewallPolicy {
+        FirewallPolicy::Connected {
+            peer_endpoints: vec![relay()],
+            tunnel: TunnelMetadata {
+                interface: "tun7".to_owned(),
+                ips: vec!["10.65.1.2".parse().unwrap()],
+                ipv4_gateway: "10.64.0.1".parse().unwrap(),
+                ipv6_gateway: None,
+            },
+            allow_lan,
+            dns_config: DnsConfig::default().resolve(&["10.64.0.1".parse().unwrap()]),
+        }
+    }
+
+    fn position(rules: &str, needle: &str) -> usize {
+        rules
+            .lines()
+            .position(|rule| rule.contains(needle))
+            .unwrap_or_else(|| panic!("missing rule: {needle}\n{rules}"))
+    }
+
+    #[test]
+    fn anchor_precedes_filter_rules() {
+        assert!(!is_anchor_first(USER_RULES));
+        let rules = with_anchor(USER_RULES);
+        assert!(is_anchor_first(&rules));
+        assert_eq!(position(&rules, "scrub"), 0);
+        assert_eq!(with_anchor(&rules), rules);
+        assert_eq!(without_anchor(&rules), USER_RULES);
+    }
+
+    #[test]
+    fn anchor_after_other_rules_is_moved() {
+        let rules = format!("{USER_RULES}anchor \"mullvad\" all\n");
+        assert!(!is_anchor_first(&rules));
+        assert_eq!(with_anchor(&rules), with_anchor(USER_RULES));
+        assert!(is_anchor_first(&with_anchor("")));
+    }
+
+    #[test]
+    fn all_rules_are_quick_and_end_with_block() {
+        for policy in [
+            connected(true),
+            connected(false),
+            FirewallPolicy::Disconnecting { allow_lan: true },
+            FirewallPolicy::Blocked {
+                allow_lan: false,
+                allowed_endpoint: None,
+            },
+        ] {
+            let rules = build_rules(&policy, Some(504), RuleLogging::All);
+            assert!(rules.lines().all(|rule| rule.contains(" quick ")));
+            assert!(rules.ends_with(
+                "block return out log (all) quick all\nblock drop log (all) quick all\n"
+            ));
+        }
+    }
+
+    #[test]
+    fn dns_is_blocked_before_lan_and_tunnel_are_allowed() {
+        let rules = build_rules(&connected(true), None, RuleLogging::None);
+        let block_dns = position(
+            &rules,
+            "block return out quick proto { tcp udp } to any port 53",
+        );
+        assert!(
+            position(
+                &rules,
+                "on tun7 inet proto { tcp udp } to 10.64.0.1 port 53"
+            ) < block_dns
+        );
+        assert!(position(&rules, "to 192.0.2.10 port 51820 user 0") < block_dns);
+        assert!(position(&rules, "pass out quick to 192.168.0.0/16") > block_dns);
+        assert!(position(&rules, "pass quick on tun7 all") > block_dns);
+    }
+
+    #[test]
+    fn lan_is_blocked_unless_allowed() {
+        let rules = build_rules(&connected(false), None, RuleLogging::None);
+        assert!(!rules.contains("192.168.0.0/16"));
+    }
+
+    #[test]
+    fn excluded_programs_bypass_only_the_tunnel() {
+        let rules = build_rules(&connected(false), Some(504), RuleLogging::None);
+        assert!(rules.contains("pass out quick on ! tun7 proto tcp all group 504 no state\n"));
+        assert!(rules.contains("pass out quick on ! tun7 proto udp all group 504 keep state\n"));
+        assert!(
+            rules.contains("pass in quick on ! tun7 proto tcp all flags A/A group 504 no state\n")
+        );
+        let blocked = FirewallPolicy::Blocked {
+            allow_lan: false,
+            allowed_endpoint: None,
+        };
+        let rules = build_rules(&blocked, Some(504), RuleLogging::None);
+        assert!(rules.contains("pass out quick proto tcp all group 504 no state\n"));
+        assert!(!build_rules(&blocked, None, RuleLogging::None).contains("group"));
+    }
+
+    #[test]
+    fn parse_pf_states() {
+        let output = "\
+all tcp 192.0.2.1:22 <- 192.0.2.7:50123       ESTABLISHED:ESTABLISHED
+   age 00:01:02, expires in 24:00:00, 10:10 pkts, 1000:1000 bytes, rule 1
+   id: 3049306b00000000 creatorid: 7b0731b8
+all udp 192.0.2.1:4000 (10.0.0.5:4000) -> 192.0.2.53:53       MULTIPLE:SINGLE
+   id: 3049306b00000001 creatorid: 7b0731b8
+all tcp 2001:db8::1[4001] -> 2001:db8::2[443]       ESTABLISHED:ESTABLISHED
+   id: 3049306b00000002 creatorid: 7b0731b8
+";
+        let states = parse_states(output);
+        assert_eq!(states.len(), 3);
+        assert_eq!(states[0].id, "3049306b00000000/7b0731b8");
+        assert_eq!(states[0].local, "192.0.2.1:22".parse().unwrap());
+        assert_eq!(states[0].remote, "192.0.2.7:50123".parse().unwrap());
+        assert_eq!(states[1].remote, "192.0.2.53:53".parse().unwrap());
+        assert_eq!(states[2].remote, "[2001:db8::2]:443".parse().unwrap());
+    }
+
+    #[test]
+    fn keep_only_allowed_states() {
+        let state = |protocol: &str, local: &str, remote: &str| PfState {
+            id: String::new(),
+            protocol: protocol.to_owned(),
+            local: local.parse().unwrap(),
+            remote: remote.parse().unwrap(),
+        };
+        let relay = state("udp", "192.168.1.5:1000", "192.0.2.10:51820");
+        let web = state("tcp", "192.168.1.5:1000", "198.51.100.1:443");
+        let tunneled = state("tcp", "10.65.1.2:1000", "198.51.100.1:443");
+        let lan = state("tcp", "192.168.1.5:22", "192.168.1.6:1000");
+        let lan_dns = state("udp", "192.168.1.5:1000", "192.168.1.1:53");
+
+        let policy = connected(true);
+        assert!(!should_delete_state(&policy, &relay));
+        assert!(!should_delete_state(&policy, &tunneled));
+        assert!(!should_delete_state(&policy, &lan));
+        assert!(should_delete_state(&policy, &lan_dns));
+        assert!(should_delete_state(&policy, &web));
+        assert!(should_delete_state(&connected(false), &lan));
+
+        let disconnecting = FirewallPolicy::Disconnecting { allow_lan: false };
+        assert!(should_delete_state(&disconnecting, &relay));
+        assert!(should_delete_state(&disconnecting, &tunneled));
+    }
+}
