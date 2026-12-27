--- app/SupportedApps.php.orig	2026-12-01 19:04:59 UTC
+++ app/SupportedApps.php
@@ -157,7 +157,7 @@ abstract class SupportedApps
     {
         // $list_url = 'https://apps.heimdall.site/list';
         $list_url = config('app.appsource').'list.json';
-        $client = new Client(['http_errors' => false, 'verify' => false, 'timeout' => 15, 'connect_timeout' => 15]);
+        $client = new Client(['http_errors' => false, 'timeout' => 15, 'connect_timeout' => 15]);
 
         return $client->request('GET', $list_url);
     }
@@ -182,7 +182,7 @@ abstract class SupportedApps
 
         $zipurl = config('app.appsource').'files/'.$app->sha.'.zip';
 
-        $client = new Client(['http_errors' => false, 'timeout' => 60, 'connect_timeout' => 15, 'verify' => false]);
+        $client = new Client(['http_errors' => false, 'timeout' => 60, 'connect_timeout' => 15]);
         $res = $client->request('GET', $zipurl);
 
         // Something went wrong?
