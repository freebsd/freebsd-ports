--- tests/t8050-valgrind-regress.pl.orig	2026-12-26 10:22:58 UTC
+++ tests/t8050-valgrind-regress.pl
@@ -19,6 +19,9 @@ my $suppfile = "$topsrc/tests/common.supp";
 my $suppfile = "$topsrc/tests/common.supp";
 &LibGsfTest::report_skip ("file $suppfile does not exist") unless -r $suppfile;
 
+my $valhelp = `valgrind --help 2>&1`;
+&LibGsfTest::report_skip ("Valgrind is not available") unless defined $valhelp;
+
 my @tests = (
     # out-of-bounds write in GsfOutputMemory::vprintf after seek past EOF
     'test-regress-outmem-printf',
