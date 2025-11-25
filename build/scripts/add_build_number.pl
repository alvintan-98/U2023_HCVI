#!/usr/bin/perl -w
#
# Script to replace 0123456789: placeholder string in Release_Notes from
# WebWorks including the PDF file.  There is special formatting of the text
# in the FrameMaker to use a mono-spaced font to make the PDF contain the raw
# strings which can be more easily replaced with a fairly simple "same length"
# string replacement in the PDF.  The HTML and other text files are far simpler.
#
# brinaldo 2021-05-18

use strict;

my $bn = $ARGV[0];
if (length($bn) != 6) {
  print "ERROR: Build number must be 6 digits\n";
  exit 1;
}
my $rdir = $ARGV[1];
if ( ! -d $rdir ) {
  print "ERROR: $rdir is not a directory\n";
  exit 1;
}

foreach my $f (`find ${rdir}.html $rdir -type f -print0 | xargs -0 grep -l 0123456789:`) {
  chomp $f;
  my $changed = 0;
  if ($f =~ /\.pdf$/) {
    print "Processing PDF $f\n";
    system "/user/tools/LINUX/bin/pdftk $f output $f.unc uncompress";
    open IN,"<$f.unc";
    my @uncPDF = <IN>;
    close IN;
    for (my $idx = 0; $idx <= $#uncPDF; $idx++) {
      my $l = $uncPDF[$idx];
      my $oldl = $l;
      if ($l =~ /build number 0123456789:/) {
        $l =~ s/build number 0123456789:/build number $bn     /;
      } elsif ($l =~ /\(0123456789:\)Tj/) {
        $l =~ s/\(0123456789:\)Tj/($bn)Tj ()Tj/;
      }
      if ($l ne $oldl) {
        #print "BEFORE: $oldl";
        #print "AFTER_: $l";
        $changed++;
      }
      $uncPDF[$idx] = $l;
    }
    if ($changed) {
      print "Changed : $f\n";
      my $nf = "$f.new";
      open OUT,">$nf";
      foreach my $ol (@uncPDF) {
        print OUT $ol;
      }
      close OUT;
      system "mv $f $f.old";
      system "/user/tools/LINUX/bin/pdftk $nf output $f compress";
      system "rm -f $nf $f.old $f.unc";
    }
  } else {
    print "Processing file $f\n";
    my $nf = "$f.new";
    open IN,"<$f";
    open OUT,">$nf";
    while (my $l = <IN>) {
      my $oldl = $l;
      $l =~ s/0123456789:/$bn/g;
      if ($l ne $oldl) {
        #print "BEFORE: $oldl";
        #print "AFTER_: $l";
        #print "Changed : $f";
        $changed++;
      }
      print OUT $l;
    }
    close OUT;
    close IN;
    if ($changed) {
      print "Changed : $f\n";
      system "mv $f $f.old";
      system "mv $nf $f";
      system "rm -f $f.old";
    } else {
      system "rm -f $nf";
    }
  }
}
