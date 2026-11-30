--- ./lib/Smokeping.pm.orig	2025-02-19 13:45:53 UTC
+++ ./lib/Smokeping.pm
@@ -875,10 +875,8 @@
     my $date = $cfg->{Presentation}{overview}{strftime} ? 
         POSIX::strftime($cfg->{Presentation}{overview}{strftime},
                         localtime(time)) : scalar localtime(time);
+    $date =~ s|:|\\:|g;
 
-    if ( $RRDs::VERSION >= 1.199908 ){
-            $date =~ s|:|\\:|g;
-    }
     foreach my $prop (sort {exists $tree->{$a}{_order} ? ($tree->{$a}{_order} <=> $tree->{$b}{_order}) : ($a cmp $b)} 
                       grep {  ref $tree->{$_} eq 'HASH' and not /^__/ }
                       keys %$tree) {
@@ -1341,11 +1339,8 @@
                 );
     }
                 
-    my $BS = '';
-    if ( $RRDs::VERSION >= 1.199908 ){
-        $ProbeDesc =~ s|:|\\:|g;
-        $BS = '\\';
-    }
+    $ProbeDesc =~ s|:|\\:|g;
+    my $BS = '\\';
 
     for (@tasks) {
         my ($desc,$start,$end) = @{$_};
@@ -1354,9 +1349,7 @@
         my $sigtime = ($end and $end =~ /^\d+$/) ? $end : time;
         my $date = $cfg->{Presentation}{detail}{strftime} ? 
                    POSIX::strftime($cfg->{Presentation}{detail}{strftime}, localtime($sigtime)) : scalar localtime($sigtime);
-        if ( $RRDs::VERSION >= 1.199908 ){
-            $date =~ s|:|\\:|g;
-        }
+        $date =~ s|:|\\:|g;
         $end ||= 'last';
         $start = exp2seconds($start) if $mode =~ /[s]/; 
 
@@ -4688,7 +4681,7 @@
         if(defined $opt{'check'}) { verify_cfg($cfgfile); exit 0; }
         if($opt{reload})  { 
             load_cfg $cfgfile, 'noinit'; # we need just the piddir
-            kill_smoke $cfg->{General}{piddir}."/smokeping.pid", SIGHUP; 
+            kill_smoke $cfg->{General}{piddir}."/pid", SIGHUP; 
             print "HUP signal sent to the running SmokePing process, exiting.\n";
             exit 0;
         };
@@ -4697,7 +4690,7 @@
         if(defined $opt{'static-pages'}) { makestaticpages $cfg, $opt{'static-pages'}; exit 0 };
         if($opt{email})    { enable_dynamic $cfg, $cfg->{Targets},"",""; exit 0 };
     }
-    if($opt{restart})  { kill_smoke $cfg->{General}{piddir}."/smokeping.pid", SIGINT;};
+    if($opt{restart})  { kill_smoke $cfg->{General}{piddir}."/pid", SIGINT;};
 
     if($opt{logfile})      { initialize_filelog($opt{logfile}) };
 
@@ -4710,7 +4703,7 @@
                 initialize_syslog($cfg->{General}{syslogfacility}, 
                                   $cfg->{General}{syslogpriority});
         }
-        daemonize_me $cfg->{General}{piddir}."/smokeping.pid";
+        daemonize_me $cfg->{General}{piddir}."/pid";
     }
     do_log "Smokeping version $VERSION successfully launched.";
 
@@ -4896,7 +4889,7 @@
             my $new_conf = Smokeping::Slave::submit_results $slave_cfg,$cfg,$myprobe,$probes;
             if ($new_conf && !$gothup){
                 do_log('server has new config for me ... HUPing the parent');
-                kill_smoke $cfg->{General}{piddir}."/smokeping.pid", SIGHUP; 
+                kill_smoke $cfg->{General}{piddir}."/pid", SIGHUP; 
                 # wait until the parent signals back if it didn't already
                 sleep if (!$gothup);
                 if (!$gothup) {
