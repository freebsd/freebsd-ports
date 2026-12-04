--- vendor/github.com/influxdata/telegraf/plugins/inputs/net/netstat.go.orig	2026-12-03 23:36:15 UTC
+++ vendor/github.com/influxdata/telegraf/plugins/inputs/net/netstat.go
@@ -24,6 +24,13 @@ func (ns *NetStats) Gather(acc telegraf.Accumulator) e
 }
 
 func (ns *NetStats) Gather(acc telegraf.Accumulator) error {
+	if fields, err := nativeNetstatFields(); fields != nil || err != nil {
+		if err != nil {
+			return fmt.Errorf("error getting TCP state counts: %s", err)
+		}
+		acc.AddFields("netstat", fields, map[string]string{})
+		return nil
+	}
 	netconns, err := ns.ps.NetConnections()
 	if err != nil {
 		return fmt.Errorf("error getting net connections info: %s", err)
