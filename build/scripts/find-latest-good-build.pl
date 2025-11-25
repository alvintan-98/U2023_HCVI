#!/usr/bin/perl -w
use strict;

#------------------------------------------------------------------------------
#
# This script finds the latest good nightly build for the specified branch.
#
# Usage: find-latest-good-release.pl <branch-name> <architecture>
#
# E.g:  find-latest-good-release.pl U1909 x86_64_linux_3.10.0
#
#------------------------------------------------------------------------------

my $branch = $ARGV[0];
my $arch   = $ARGV[1];
my @builds;

opendir(DIR, "/opt/ltx/releases") || die $!;
my @dirs = readdir(DIR);
closedir(DIR);

foreach my $dir (@dirs)
{
    push(@builds, $dir) if ($dir =~ /$branch\.\w\w\d+$/)
}

foreach my $build (sort byDate @builds)
{
    if (isBuildGood($build))
    {
        print "$build\n";
        last;
    }
}


#------------------------------------------------------------------------------
#
# Checks if the build is good, e.g: three zeros
#
#------------------------------------------------------------------------------

sub isBuildGood
{
    my ($build) = @_;
    my $good = 0;

    open(FILE, "/opt/ltx/releases/$build/working/$arch/BuildSummary.xml") || return 0;
    while (<FILE>)
    {
        ++$good if (/<Error>0<\/Error>/);
        ++$good if (/<Warning>0<\/Warning>/);
        ++$good if (/<Failure>0<\/Failure>/);
    }
    close(FILE);

    return $good == 3;
}


#------------------------------------------------------------------------------
#
# Sorts build names in reverse order by their date. The most recent build will
# be first.
#
#------------------------------------------------------------------------------

sub byDate
{
    $a =~ /(\d+)$/;
    my $first = $1;

    $b =~ /(\d+)$/;
    my $second = $1;

    return $second cmp $first;
}

