#!/usr/bin/perl
#
# This script replaces this stuff from win_rules.mk:
#
#        echo EXPORTS > $@
#        dumpbin /symbols ${CPPOBJECTS} ${EXTRAOBJECTS} | ${GREP} External | ${GREP} SECT | ${GREP} -v -f ${GREP_EXCLUDE} | ${CUT} -d "|" -f 2 | ${CUT} -d " " -f 2 >> $@
#
# So now it looks like this:
#
#	mkdef.pl ${CPPOBJECTS} ${EXTRAOBJECTS} -o $@
#
# This has the benefit of making it look nicer and it speeds things up.
#
# 17-Nov-2004 Bery Rinaldo

my $outfile = "";
my $infiles = "";

while ($_ = $ARGV[0]) {
  if (/^-o$/) { shift(@ARGV); $outfile = $ARGV[0]; }
  else        { $infiles .= " $ARGV[0]"; }
  shift(@ARGV);
}

if ($infiles eq "") {
  exit 1;
}

# Convert forward slash to back slash so that dumpbin does not interpret the /filepath
# as a command line option.  This is only a problem in a view that uses a mapped drive
# where VIEW_ROOT is null (either a dynamic or snapshot view mapped to a drive) and
# the file path does not contain a drive letter. If a drive letter is included, then
# the forward slashes are acceptable.
$infiles =~ s#/#\\\\#g;

if ($outfile eq "") {
  *OUT = *STDOUT;
} else {
  open(OUT,">$outfile");
}

print OUT "EXPORTS\n";
foreach $line (`dumpbin /symbols $infiles`) {
  chomp($line);
  if ( $line =~ /External/ &&
       $line =~ /SECT/ &&
       $line !~ /__TI2PAD/ &&
       $line !~ /__CTA2PAD/ &&
       $line !~ /deleting destructor/ ) {
    $line =~ s/^.*\| //;
    $line =~ s/ .*$//;
    print OUT "$line\n";
  }
}
if ($outfile ne "") {
  close(OUT);
}
exit 0;

