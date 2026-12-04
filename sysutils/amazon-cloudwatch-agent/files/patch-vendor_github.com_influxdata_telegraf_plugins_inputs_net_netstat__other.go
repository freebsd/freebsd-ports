--- /dev/null
+++ vendor/github.com/influxdata/telegraf/plugins/inputs/net/netstat_other.go
@@ -0,0 +1,7 @@
+//go:build !freebsd
+
+package net
+
+func nativeNetstatFields() (map[string]interface{}, error) {
+	return nil, nil
+}
