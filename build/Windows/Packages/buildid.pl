#!/usr/bin/perl -w
use strict;
use POSIX;
use Time::Local;

my ($sec,$min,$hour,$mday,$mon,$year,$wday,$yday,$isdst) = localtime();
my $hdate = sprintf "%04d%02d%02d",$year+1900,$mon+1,$mday;

if (defined($ENV{BUILDNAME})) {
  if ($ENV{BUILDNAME} =~ /^[A-Z].*\.[WST][WJX](\d\d\d\d\d\d\d\d)/) {
    $hdate = $1;
  }
}

my $CC_OFFSET = 19;

my ($cc,$yy,$mm,$dd,$mmhhss) = unpack "A2A2A2A2A6", $hdate;

my $c = $cc - $CC_OFFSET;
my $y = $yy + 0;
my $m = $mm - 1;
my $d = $dd + 0;
my $doy = (localtime(timelocal(12,0,0,$d,$m,$y)))[7] + 1;
print "$c.$y.$doy\n";
