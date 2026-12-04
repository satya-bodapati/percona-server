# Print the tmp table and filesort figures of every slow query log entry whose
# statement matches $sp_counters_pattern, one line per entry in log order.
#
# Tmp_table_sizes is printed as "zero" or "non-zero", since the byte count
# depends on the engine's allocation unit.
#
# Arguments:
# - log_file_full_path:  set by include/log_start.inc
# - sp_counters_pattern: perl regexp matched against the statement line

perl;
  my $log_path = $ENV{'log_file_full_path'};
  my $pattern = $ENV{'sp_counters_pattern'};

  open(my $log, "<", $log_path)
    or die("Cannot open file $log_path: $!\n");
  my ($tmp, $filesort) = ("", "");
  while (<$log>) {
    chomp;
    if (/^# Tmp_tables: (\d+)  Tmp_disk_tables: (\d+)  Tmp_table_sizes: (\d+)  Tmp_disk_table_sizes: \d+$/) {
      $tmp = "Tmp_tables: $1  Tmp_disk_tables: $2  Tmp_table_sizes: " .
             ($3 == 0 ? "zero" : "non-zero");
    } elsif (/^# Full_scan: \S+  Full_join: \S+  (Tmp_table: \S+)  Tmp_table_on_disk: \S+$/) {
      $tmp .= "  $1";
    } elsif (/^# (Filesort: \S+)  Filesort_on_disk: \S+  Merge_passes: \d+$/) {
      $filesort = $1;
    } elsif (!/^#/ && /$pattern/) {
      die("No tmp table or filesort figures logged for: $_\n")
        if $tmp eq "" || $filesort eq "";
      print "$_\n    $tmp  $filesort\n";
      ($tmp, $filesort) = ("", "");
    }
  }
  close($log);
EOF
