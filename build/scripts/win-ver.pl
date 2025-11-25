#!/usr/bin/perl
use strict;
use warnings;

#BEGIN
#{
#	push (@INC, "\\\\et\\sw\\ActiveState\\ActivePerl\\lib");
#}

my $arch = $ENV{PROCESSOR_ARCHITEW6432};
$arch = $ENV{PROCESSOR_ARCHITECTURE} if (!defined($arch));

my $ver = getOutput("ver");
$ver =~ /(\d+.\d+)/;

my $result = lc("$arch"."_windows_".$1);
print "$result\n";


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub getOutput
{
	my ($cmd) = @_;

   	my $output = `$cmd`;
	die $! if ($?);

	chomp($output);
	return $output;
}

