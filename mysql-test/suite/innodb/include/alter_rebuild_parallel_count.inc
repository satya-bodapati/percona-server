# Print how many builds of the index ARP_INDEX (default PRIMARY) linked more
# than one leaf range, in the lines of the error log SEARCH_FILE written since
# the test started. With ARP_RESET set, only note where the test starts.
--perl
use strict;
my $file = $ENV{'SEARCH_FILE'} or die "SEARCH_FILE not set";
my $index = $ENV{'ARP_INDEX'} || 'PRIMARY';
my $start_file = "$ENV{'MYSQLTEST_VARDIR'}/tmp/alter_rebuild_parallel.start";
open(my $fh, '<', $file) or die "Cannot open $file: $!";
my @lines = <$fh>;
close($fh);
if ($ENV{'ARP_RESET'}) {
  open(my $out, '>', $start_file) or die "Cannot write $start_file: $!";
  print $out scalar(@lines) . "\n";
  close($out);
} else {
  open(my $in, '<', $start_file) or die "Cannot open $start_file: $!";
  my $start = <$in>;
  close($in);
  chomp($start);
  my $n = grep { /Linking ([2-9]|[1-9][0-9]+) leaf ranges of index `\Q$index\E`/ }
          @lines[$start .. $#lines];
  print "Parallel builds of $index: $n\n";
}
EOF
