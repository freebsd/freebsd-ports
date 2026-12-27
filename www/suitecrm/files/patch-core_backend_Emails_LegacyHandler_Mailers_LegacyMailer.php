--- core/backend/Emails/LegacyHandler/Mailers/LegacyMailer.php.orig	2026-12-18 13:55:34 UTC
+++ core/backend/Emails/LegacyHandler/Mailers/LegacyMailer.php
@@ -71,7 +71,7 @@ class LegacyMailer extends LegacyHandler
         return $this->lastError;
     }
 
-    public function send(Email $message, ?Envelope $envelope = null, Record $outbound = null, array $options = []): bool
+    public function send(Email $message, ?Envelope $envelope = null, ?Record $outbound = null, array $options = []): bool
     {
         $this->init();
         $this->startLegacyApp();
@@ -130,7 +130,7 @@ class LegacyMailer extends LegacyHandler
      */
     public function setupSugarMailer(
         Email $message,
-        \OutboundEmailAccounts $outboundEmail = null,
+        ?\OutboundEmailAccounts $outboundEmail = null,
         array $attachments = [],
         array $options = []
     ): ?\SugarPHPMailer {
