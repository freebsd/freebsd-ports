--- lib/Mail/Milter/Authentication/Config.pm.orig	2026-11-22 23:57:18 UTC
+++ lib/Mail/Milter/Authentication/Config.pm
@@ -23,7 +23,7 @@ our @EXPORT_OK = qw{
 };
 
 
-our $PREFIX = '/etc';
+our $PREFIX = '%%ETCDIR%%';
 our $IDENT  = 'authentication_milter';
 my  $CONFIG;
 
@@ -32,20 +32,19 @@ sub default_config {
     my $config = {
         'debug'                           => 0,
         'dryrun'                          => 0,
-        'logtoerr'                        => 0,
-        'error_log'                       => '/var/log/authentication_milter.err',
+        'log_dispatchouli'                => {},
         'extended_log'                    => 1,
         'legacy_log'                      => 0,
-        'connection'                      => 'inet:12345@localhost',
-        'umask'                           => '0007',
-        'runas'                           => 'nobody',
-        'rungroup'                        => 'nogroup',
-        'listen_backlog'                  => 20,
+        'connection'                      => 'unix:%%RUNDIR%%/auth_milter.sock',
+        'umask'                           => '0077',
+        'runas'                           => '%%DEFAULT_USER%%',
+        'rungroup'                        => '%%DEFAULT_GROUP%%',
+        'listen_backlog'                  => 200,
         'check_for_dequeue'               => 60,
-        'min_children'                    => 20,
-        'max_children'                    => 200,
-        'min_spare_children'              => 10,
-        'max_spare_children'              => 20,
+        'min_children'                    => 1,
+        'max_children'                    => 2,
+        'min_spare_children'              => 1,
+        'max_spare_children'              => 1,
         'max_requests_per_child'          => 200,
         'protocol'                        => 'milter',
         'connect_timeout'                 => 30,
@@ -64,9 +63,9 @@ sub default_config {
         'ip_map'                          => {},
         'authserv_id'                     => '',
         'handlers'                        => {},
-        'cache_dir'                       => '/var/cache/authentication_milter',
-        'spool_dir'                       => '/var/spool/authentication_milter',
-        'lib_dir'                         => '/var/lib/authentication_milter',
+        'cache_dir'                       => '%%CACHEDIR%%',
+        'spool_dir'                       => '%%SPOOLDIR%%',
+        'lib_dir'                         => '%%VARLIBDIR%%',
         'lock_file'                       => '',
     };
 
@@ -107,7 +106,7 @@ sub setup_config {
         else {
             if ( $EUID == 0 && -d "/var/$type" && -w "/var/$type" ) {
                 # We are root, create in global space if it exists and is writable
-                $dir = '/var/'.$type.'/authentication_milter';
+                $dir = '/var/'.$type.'/auth_milter';
                 mkdir $dir if ! -e $dir;
                 # Create the subdir for this IDENT
                 $dir .= '/'.$safe_ident;
@@ -122,7 +121,7 @@ sub setup_config {
             else {
                 # We are a user, or have no writable global space, Create something in a temporary space
                 $dir = join( '_',
-                  '/tmp/authentication_milter',
+                  '/tmp/auth_milter',
                   $type,
                   $EUID,
                   $safe_ident,
