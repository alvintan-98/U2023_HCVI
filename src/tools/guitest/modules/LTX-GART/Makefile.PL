#!/usr/bin/perl
# LTX::GART ($Id: Makefile.PL,v 1.15 2004/01/16 23:41:42 ctrondlp Exp $)

use strict;
use warnings;
use ExtUtils::MakeMaker;


# Write core documentation and the POD that Makefile uses.
WriteDocumentation();

# See lib/ExtUtils/MakeMaker.pm for details of how to influence
# the contents of the Makefile that is written.
WriteMakefile(
	'NAME' => 'LTX::GART',
	($] ge '5.005') ? (
		'AUTHOR' => 'Dennis K. Paulsen <ctrondlp@users.sourceforge.net>',
		'ABSTRACT' => 'Collection of functions for LTX GUI testing/interaction.',
	) : (),
	'VERSION_FROM' => 'GART.pm', # Finds $VERSION
	'MAN3PODS' => (-r 'LTX-GART.POD~') ? {'LTX-GART.POD~' => '$(INST_MAN3DIR)/LTX::GART.$(MAN3EXT)'} : {},
	'LIBS'  => ['-L/usr/X11R6/lib -L/usr/X/lib -lX11 -lXtst -lXext'], # e.g., '-lm'
	'DEFINE' => '-DNDEBUG', # e.g., '-DHAVE_SOMETHING'
	'INC'   => '-I/usr/X11R6/include -I/usr/X/include', # e.g., '-I/usr/include/other'
	'clean' => {FILES => 'LTX-GART.POD~'},
	'CCFLAGS' => '-Wall',
	'OPTIMIZE' => '-O2'
);


# Subroutine: WriteDocumentation 
# Description: This function is implemented to combine the
#			   files containing POD, generate the documentation
#			   in HTML/plain-text formats, and support the
#			   Makefile's MAN3 transformation/installation.
sub WriteDocumentation {
	my $podfile = 'LTX-GART.POD~';
	
	# Combine POD containing files into one.  Don't love
	# the system() calls, but acceptable as short-term.
	system("cat GART.pm >$podfile");
	system("cat GART.xs >>$podfile");

	# Check POD
	if ( system("podchecker $podfile &>/dev/null") != 0 ) {
		print "POD validation failed!  Documentation will not be written.\n";
		return(0);	
	}
	
	# Generate Text and HTML documents
	print "Writing documentation for LTX::GART\n";
	system("pod2text $podfile docs/LTX-GART.txt");
	system("pod2html --infile=$podfile --outfile=docs/LTX-GART.html");

	# If symlink subroutine is supported, create the README link
	if ( eval {symlink('', ''); 1} ) {
		symlink('docs/LTX-GART.txt', 'README');
	}

	# Clean up misc. files.  Leaving LTX-GART.POD~ around for
	# Makefile use
	unlink <pod*.x??>;
	
	return(1);	
}

