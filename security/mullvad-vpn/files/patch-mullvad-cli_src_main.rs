--- mullvad-cli/src/main.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-cli/src/main.rs
@@ -92,6 +92,7 @@ enum Cli {
     AntiCensorship(anti_censorship::AntiCensorship),
 
     #[clap(subcommand)]
+    #[cfg(not(target_os = "freebsd"))]
     SplitTunnel(split_tunnel::SplitTunnel),
 
     /// Return the state of the VPN tunnel
@@ -190,6 +191,7 @@ async fn main() -> Result<()> {
         } => reset::handle_settings_reset(assume_yes, preserve).await,
         Cli::Relay(cmd) => cmd.handle().await,
         Cli::Tunnel(cmd) => cmd.handle().await,
+        #[cfg(not(target_os = "freebsd"))]
         Cli::SplitTunnel(cmd) => cmd.handle().await,
         Cli::Status { cmd, args } => status::handle(cmd, args).await,
         Cli::CustomList(cmd) => cmd.handle().await,
