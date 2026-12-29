--- src/common/core/antibot/antibot.lua.orig	2026-12-10 00:18:54 UTC
+++ src/common/core/antibot/antibot.lua
@@ -896,7 +896,7 @@ function antibot:display_challenge()
 	-- Captcha case
 	if self.session_data.type == "captcha" then
 		local chall_captcha = captcha_new()
-		chall_captcha:font("/usr/share/bunkerweb/core/antibot/files/font.ttf")
+		chall_captcha:font("/usr/local/share/bunkerweb/common/core/antibot/files/font.ttf")
 		chall_captcha:string(self.session_data.captcha)
 		chall_captcha:generate()
 		template_vars.captcha = base64_encode(chall_captcha:jpegStr(70))
@@ -943,7 +943,7 @@ function antibot:display_challenge()
 		end
 		-- Older PRO custom-page roots do not contain the bundled ALTCHA views.
 		if not altcha_template then
-			altcha_template = template.new({ root = "/usr/share/bunkerweb/core/antibot/files" })
+			altcha_template = template.new({ root = "/usr/local/share/bunkerweb/common/core/antibot/files" })
 		end
 		render_challenge = altcha_template.render_file
 	end
