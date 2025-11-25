#!/usr/bin/perl -w
use strict;
use File::Basename;

my $debug = 0;
my $viewroot = `cleartool pwv -root`;
chomp $viewroot;

my ($sec,$min,$hour,$mday,$mon,$year,$wday,$yday,$isdst) = localtime();
my $ts = sprintf "%04d%02d%02d-%02d%02d%02d",$year+1900,$mon+1,$mday,$hour,$min,$sec;
my $tmpdir = "$ENV{'TEMP'}\\PE-src-$ts";
my $zipname = "$ENV{'USERPROFILE'}\\PE-src-$ts.zip";

my @dirs = ();
open IN,"<$viewroot\\build\\top\\winlist.mk";
while (my $line = <IN>) {
  chomp $line;
  if ($line =~ /.*\(VOBS\)\/(.*) \\/) {
    push @dirs,$1;
  }
}
close IN;
my %tops = ();
my %dtrack = ();
foreach my $dir (sort @dirs) {
  my $found = 0;
  my $chk = $dir;
  while ($chk =~ m|/|) {
    $chk = dirname($chk);
    if (defined($dtrack{$chk})) {
      print "Already copied $chk skip $dir\n" if ($debug);
      $found = 1;
    }
  }
  $tops{$chk} = 1;
  if (!$found) {
    $dtrack{$dir} = 1;
    print "Copying $dir ...\n";
    my $wdir = $dir;
    $wdir =~ s,/,\\,g;
    my $mdout = `md $tmpdir\\$wdir`;
    if ($? != 0) {
      print "Error $? from: md $tmpdir\\$wdir\n";
    }
    my $xcout = `xcopy /q /e /y $viewroot\\$wdir $tmpdir\\$wdir`;
    if ($? != 0) {
      print "Error $? from: xcopy /q /e /y $viewroot\\$wdir $tmpdir\\$wdir\n";
    }
  }
}

my $topdirs = "";
foreach my $t (sort keys %tops) {
  $topdirs .= "$tmpdir\\$t, "
}
$topdirs =~ s/, $//;
print "Creating $zipname ...\n";
my $cmd = "powershell Compress-Archive -Path $topdirs -DestinationPath $zipname";
print "$cmd\n" if ($debug);
my $re = system $cmd;
print "Return: $re\n" if ($debug);
if ($re == 0) {
  system "rd /q /s $tmpdir";
  print "\nCreated $zipname\n";
} else {
  print "\nError: There was a problem creating $zipname -- $!\n";
  print "Temporary directory $tmpdir not removed.\n";
  print "To clean up, run: rd /q /s $tmpdir\n";
}
exit $re;
