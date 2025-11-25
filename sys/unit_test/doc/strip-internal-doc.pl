#!/usr/bin/perl -w
use strict;

my $echo = 1;

while(<>)
{
	$echo = 0 if (/INTERNAL_ONLY_START/);
	print $_ if $echo;
	$echo = 1 if (/INTERNAL_ONLY_END/);
}

