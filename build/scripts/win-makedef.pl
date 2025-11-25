#!/usr/bin perl -w
use strict;

# This script makes a windows .def file which declares all the external symbols to be exported from a library

my $libname = shift(@ARGV);

print "LIBRARY $libname\n";
print "EXPORTS\n";

foreach my $file (@ARGV)
{
	open(FILE, "dumpbin.exe /symbols $file |") || die $!;
	while (<FILE>)
	{
		next if (/deleting destructor/);
		print "$1\n" if (/SECT.* .* External\s+\| (\S*)/);
	}
	close(FILE);
}
