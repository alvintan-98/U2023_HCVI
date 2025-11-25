#!/et/sw/bin/perl -w
use strict;
use Cwd 'abs_path';

my $bvfile = "/vobs/source/include/user/BaselineVersion";
if ( ! -f $bvfile ) {
  $bvfile = "../../../../source/include/user/BaselineVersion";
  if ( ! -f $bvfile ) {
    $bvfile = abs_path($0);
    $bvfile =~ s,ltx_libs/install/Components/unison-tools,source/include/user/BaselineVersion,;
  }
}

my $version = undef;
if ( -f $bvfile ) {
  #print STDERR "Using $bvfile\n";
  open VER,"<$bvfile";
  $version = <VER>;
  close VER;
}

if (!defined($version)) {
  #print STDERR "Computing version with view2bldate.pl\n";
  $version = `//et/sw/bin/view2bldate.pl -p -n`;
}

if (!defined($version)) {
  print STDERR "ERROR: Version cannot be determined\n";
  $version = "ERROR";
}
#print STDERR "Set version to $version\n";
chomp $version;

if ($#ARGV >= 0) {
  my $ifile = $ARGV[0];
  my $ofile = $ifile . ".$$.tmp";
  open OUT,">$ofile";
  open IN,"<$ifile";
  while (my $line = <IN>) {
    $line =~ s/\$VERSION/$version/g;
    print OUT $line;
  }
  close IN;
  close OUT;
  unlink $ifile;
  rename $ofile,$ifile;
} else {
  while (my $line = <STDIN>) {
    $line =~ s/\$VERSION/$version/g;
    print $line;
  }
}
exit 0;
