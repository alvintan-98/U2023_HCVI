#!/usr/bin/perl -w
use strict;

use File::Basename;

my $tarball = $ARGV[0];
my $metafile = $ARGV[1];
my $destdir = dirname($metafile);

my %allfiles = ();
my @alldocs = ();
my @reqdocs = ();
my %doctops = ();                    # Find the top level directories only once
$doctops{"Exports"} = 1;             # exclude this
$doctops{"WebWorks_Reports"} = 1;    # exclude this too
open TARPIPE,"tar ztf $tarball|";
while (my $line = <TARPIPE>) {
  chomp $line;
  $allfiles{$line} = 1;
  if ($line =~ /(.*?)\//) {
    if (!defined($doctops{$1})) {
      $doctops{$1} = 1;
      push @alldocs,$1;
    }
  }
}
close TARPIPE;

open LIST,'>',"$destdir/docs-online-help.list";
foreach my $top (sort @alldocs) {
  print LIST "common/unison_doc/$top\n";
  # Added 2020-01-06 SPR178802 new top-level files from Reverb
  foreach my $ext (".html", "_ix.html", "_sx.js") {
    if (defined($allfiles{"$top$ext"})) {
      print LIST "common/unison_doc/$top$ext\n";
    }
  }
}
close LIST;
print "Created $destdir/docs-online-help.list\n";

open INFO,'>',"$destdir/docs-online-help.info";
print INFO "Summary: online help documentation\n";
close INFO;
print "Created $destdir/docs-online-help.info\n";

sleep 2; # make sure the metafile is last...for makefile stuff

# add in the base package to the docset - only do this after above processing is done
# also add in the decon plugin docs minus the ucst one...
foreach my $dlist (sort glob ("/vobs/ltx_libs/install/Components/docs-*.list")) {
  $dlist =~ s,/vobs/ltx_libs/install/Components/docs-,,;
  $dlist =~ s,\.list,,;
  if ($dlist !~ /ucst/) {
    push @reqdocs,$dlist;
    print "Added $dlist to the list\n";
  }
}
open META,'>',$metafile;
open METAHEAD,'<',"docset.meta";
while (my $ml = <METAHEAD>) {
  print META $ml;
}
close METAHEAD;
print META "-rq 'unison-RELNAME-docs-online-help'\n";
foreach my $pkg (sort @reqdocs) {
  print META "-rq 'unison-RELNAME-docs-$pkg'\n";
}
close META;
print "Created $metafile\n";

exit 0;
