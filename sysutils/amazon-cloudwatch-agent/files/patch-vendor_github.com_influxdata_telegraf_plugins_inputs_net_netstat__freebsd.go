--- /dev/null
+++ vendor/github.com/influxdata/telegraf/plugins/inputs/net/netstat_freebsd.go
@@ -0,0 +1,44 @@
+//go:build freebsd
+
+package net
+
+import (
+	"encoding/binary"
+	"fmt"
+
+	"golang.org/x/sys/unix"
+)
+
+// Field per TCPS_* state, in <netinet/tcp_fsm.h> order.
+var tcpStateFields = [...]string{
+	"tcp_close", "tcp_listen", "tcp_syn_sent", "tcp_syn_recv",
+	"tcp_established", "tcp_close_wait", "tcp_fin_wait1", "tcp_closing",
+	"tcp_last_ack", "tcp_fin_wait2", "tcp_time_wait",
+}
+
+// nativeNetstatFields reads the kernel's per-state TCP counters and the
+// UDP PCB count, as netstat(1) does, instead of running lsof(8).
+func nativeNetstatFields() (map[string]interface{}, error) {
+	b, err := unix.SysctlRaw("net.inet.tcp.states")
+	if err != nil {
+		return nil, fmt.Errorf("net.inet.tcp.states: %w", err)
+	}
+	if len(b) < len(tcpStateFields)*8 {
+		return nil, fmt.Errorf("net.inet.tcp.states: %d bytes", len(b))
+	}
+	fields := map[string]interface{}{"tcp_none": 0}
+	for i, name := range tcpStateFields {
+		fields[name] = int(binary.NativeEndian.Uint64(b[i*8:]))
+	}
+
+	// struct xinpgen { ksize_t xig_len; u_int xig_count; ... }
+	b, err = unix.SysctlRaw("net.inet.udp.pcblist")
+	if err != nil {
+		return nil, fmt.Errorf("net.inet.udp.pcblist: %w", err)
+	}
+	if len(b) < 12 {
+		return nil, fmt.Errorf("net.inet.udp.pcblist: %d bytes", len(b))
+	}
+	fields["udp_socket"] = int(binary.NativeEndian.Uint32(b[8:]))
+	return fields, nil
+}
