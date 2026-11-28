# Print how many clustered index builds in the error log SEARCH_FILE linked
# more than one leaf range since the test started. With ARP_RESET set, only
# note the count so far as the start.
--perl
use strict;
my $file = $ENV{'SEARCH_FILE'} or die "SEARCH_FILE not set";
my $start_file = "$ENV{'MYSQLTEST_VARDIR'}/tmp/alter_rebuild_parallel.start";
open(my $fh, '<', $file) or die "Cannot open $file: $!";
my $n = 0;
while (<$fh>) {
  $n++ if /Linking ([2-9]|[1-9][0-9]+) leaf ranges of index `PRIMARY`/;
}
close($fh);
if ($ENV{'ARP_RESET'}) {
  open(my $out, '>', $start_file) or die "Cannot write $start_file: $!";
  print $out "$n\n";
  close($out);
} else {
  open(my $in, '<', $start_file) or die "Cannot open $start_file: $!";
  my $start = <$in>;
  close($in);
  chomp($start);
  print "Parallel builds of PRIMARY: " . ($n - $start) . "\n";
}
EOF
