#====================================================
#
# Description:
#    This script creates a UNO with included source and header files as well as
#    include paths. The UNO file can be later used in TestTool to edit/compile
#    a DCV project directory.
#
# Usage: 
# /usr/bin/perl makefile_to_uno.pl -f "cpp source files" "cpp include paths" "include files" "UNO filename"
#
# This results in a <UNO filename>.uno output
#
#====================================================

use warnings;
use strict;

# Parse the command line arguments

my @cppsources   = split(' ', $ARGV[0]);
my @cppincs      = split(' ', $ARGV[1]);
my @includeFiles = split(' ', $ARGV[2]);
my $unoName      = $ARGV[3];

# Write the .uno file

open(UNO_FILE, "> $unoName") || die "$unoName: $!\n";
select(UNO_FILE);
	
# Generating Static Header

printf("Unison-UDS:U1.0:S4.3;\n\n");
printf("__ApplicationLibrary DCVCode {\n");
printf("   __LibraryPath = \"./\";\n");
printf("   __BuildPath = \"./\";\n");
printf("   __LibraryType = __Debug;\n");

# Generate the source file list

foreach my $elem (@cppsources)
{
    printf("   __Source = \"./%s\";\n", $elem);
}

# Generate the include paths

foreach my $elem (@cppincs)
{
    next if ($elem =~ /-isystem/);
    $elem =~ s/^-I//;
    printf("   __IncludePath = \"%s\";\n", $elem);
}
    
# Generating the include files

foreach my $elem (@includeFiles)
{
    printf("   __Include = \"%s\";\n", $elem);
}

# End the file

printf("}\n");
close(UNO_FILE);

