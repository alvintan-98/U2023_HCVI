#!/et/sw/bin/perl -w

my $output="#pragma once\n#define BASELINE_VERSION      \"X\"";

$output =~ s/X/$ARGV[0]/;

print "$output\n";

my $buildnumber = $ENV{'UTL_TPRA_BUILD_NUMBER'};

if ($buildnumber ne "")
{
    my $buildnumberOutput="#define BUILD_NUMBER $buildnumber";
    print "$buildnumberOutput\n";
}
