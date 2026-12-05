--- sendmail/daemon.c.orig	2026-12-02 15:00:08 UTC
+++ sendmail/daemon.c
@@ -776,6 +776,8 @@ getrequests(ENVELOPE *e)
 						anynet_ntoa(&RealHostAddr));
 			}
 
+			BLOCKLIST_INIT();
+
 			if (pipefd[0] != -1)
 			{
 				auto char c;
