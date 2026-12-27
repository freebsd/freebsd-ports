Obtained from:	https://github.com/thoj/go-ircevent/pull/148

--- vendor/github.com/thoj/go-ircevent/irc.go.orig	2026-12-13 16:29:39 UTC
+++ vendor/github.com/thoj/go-ircevent/irc.go
@@ -495,6 +495,17 @@ func (irc *Connection) Connect(server string) error {
 
 	err = irc.negotiateCaps()
 	if err != nil {
+		select {
+		case cause := <-irc.Error:
+			err = fmt.Errorf("%w: %v", err, cause)
+		default:
+		}
+		if irc.end != nil {
+			close(irc.end)
+		}
+		irc.socket.Close()
+		irc.Wait()
+		irc.end = nil
 		return err
 	}
 
@@ -520,7 +531,7 @@ func (irc *Connection) negotiateCaps() error {
 		}
 	}()
 
-	saslResChan := make(chan *SASLResult)
+	saslResChan := make(chan *SASLResult, 6)
 	if irc.UseSASL {
 		irc.RequestCaps = append(irc.RequestCaps, "sasl")
 		negotiationCallbacks = irc.setupSASLCallbacks(saslResChan)
