--- src/efs_utils_common/proxy.py.orig
+++ src/efs_utils_common/proxy.py
@@ -372,7 +372,7 @@ def write_stunnel_config_file(
         # Only support in stunnel version 5.25+.
         global_config["foreground"] = "quiet"
 
-    if any(
+    if sys.platform.startswith("freebsd") or any(
         release in system_release_version
         for release in SKIP_NO_SO_BINDTODEVICE_RELEASES
     ):
@@ -475,6 +475,10 @@ def write_stunnel_config_file(
             )
         if "client_az" in options:
             efs_config["client_az"] = options["client_az"]
+        # The uid-0 loopback peer check is opt-in since efs-proxy 4.0.2; FreeBSD
+        # reads the peer owner with net.inet.tcp.getcred, so keep it on.
+        if sys.platform.startswith("freebsd"):
+            efs_config["peer_owner_check"] = "yes"
 
         # Configured network_origin takes priority over the resolver-inferred origin
         network_origin = MountContext().network_origin_inferred
@@ -905,7 +909,9 @@ def poll_tunnel_process(tunnel_proc, fs_id, mount_completed):
 
 def get_init_system(comm_file="/proc/1/comm"):
     init_system = DEFAULT_UNKNOWN_VALUE
-    if not check_if_platform_is_mac():
+    if sys.platform.startswith("freebsd"):
+        init_system = "rc"
+    elif not check_if_platform_is_mac():
         try:
             with open(comm_file) as f:
                 init_system = f.read().strip()
@@ -954,6 +960,25 @@ def start_watchdog(init_system):
         else:
             logging.debug("%s is already running", WATCHDOG_SERVICE)
 
+    elif init_system == "rc":
+        # FreeBSD: use service(8) with onestart/onestatus so the watchdog
+        # runs even when the user hasn't enabled it in rc.conf.
+        rc = subprocess.call(
+            ["/usr/sbin/service", WATCHDOG_SERVICE, "onestatus"],
+            stdout=subprocess.DEVNULL,
+            stderr=subprocess.DEVNULL,
+            close_fds=True,
+        )
+        if rc != 0:
+            subprocess.Popen(
+                ["/usr/sbin/service", WATCHDOG_SERVICE, "onestart"],
+                stdout=subprocess.DEVNULL,
+                stderr=subprocess.DEVNULL,
+                close_fds=True,
+            )
+        else:
+            logging.debug("%s is already running", WATCHDOG_SERVICE)
+
     elif init_system == "launchd":
         rc = subprocess.call(
             ["launchctl", "list", WATCHDOG_SERVICE],
