#!/usr/bin/perl -w
use strict;

# Figure out all the substitutions we've to do

my %substitutions = ReadRevisions();
$substitutions{ARCH_NAME} = $ENV{ARCH_NAME};
$substitutions{UTL_TPRA_BUILD_NUMBER} = $ENV{UTL_TPRA_BUILD_NUMBER};

# Process each line in the .list file one-by-one

while (<>)
{
    # Substitute the variable name with the real value

    $_ = Substitute($_);

    print $_;
}


#------------------------------------------------------------------------------
#
# Reads the revision makefile into a map
#
#------------------------------------------------------------------------------

sub ReadRevisions
{
    my %revisions;

    my $cydoy = "";
    if (!defined($ENV{'CYDOY_VERSION'}) || $ENV{'CYDOY_VERSION'} eq "") {
        $cydoy = `/user/tools/bld_utils/bin/view2bldate -n`;
        chomp $cydoy;
    } else {
        $cydoy = $ENV{'CYDOY_VERSION'};
    }

    open(FILE, "/vobs/build/make/revisions.mk") || die $!;
    while (<FILE>)
    {
        next if (/^$/ || /^#/);  # ignore blank lines or comments
        my ($name, $dummy, $revision) = split;
        if ($revision eq "\$\(CYDOY_VERSION\)") {
            $revisions{$name} = $cydoy;
        } else {
            $revisions{$name} = $revision;
        }
    }
    close(FILE);

    return %revisions;
}


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub Substitute
{
    my ($line) = @_;

    foreach my $name (keys %substitutions)
    {
        $line =~ s/\$$name/$substitutions{$name}/g;
    }

    return $line;
}
