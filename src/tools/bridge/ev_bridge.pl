#!/usr/bin/perl
#static char *SCCS = "@(#) 4/25/94 8.11 ev_bridge.pl LTX";
# -------------------------------------------------------------------------
#     Copyright (c) 1985 - 1993 LTX Corporation
#         ALL RIGHTS RESERVED
# 
# This software is protected by the copyright law as an unpublished work.
# 
# This software is proprietary, trade secret and confidential information of
# LTX Corporation and may be disclosed and used only as authorized in a
# license agreement authorizing and controlling such use and disclosure.
# 
#             RESTRICTED RIGHTS LEGEND
# 
# Use, duplication or disclosure by the U.S. Government is subject to
# restrictions as set forth in subparagraph (c)(1)(ii) of the Rights in
# Technical Data and Computer Software clause at DFARS 252.227-7013 or
# subparagraphs (c)(1) and (2) of the Commercial Computer Software --
# Restricted Rights clause at 48 CFR 52.227-19, as applicable.
# 
#              LTX Corporation
#              LTX Park @ University Avenue
#              Westwood, Massachusetts 02090-2306
# 
# Printed in the United States of America
# -------------------------------------------------------------------------

# -------------------------------------------------------------------------
# File name: ev_bridge.pl
# Purpose: To create an enVision test program from .test and .pat files
# History:
#   12/03/92 -tt- Original program
#	12/11/92 -tt- Added Pin Group processing
#	12/14/92 -tt- Added front end search for files to be processed
#	12/30/92 -tt- Added Program_Seq and Bin_List processing
#	02/17/93 -tt- Added Test statement extractor
#	02/19/93 -tt- This file changed from test2eva.pl to ev_bridge.pl
#	02/19/93 -tt- Command line processing added to control operations performed.
#	05/24/93 -tt- Many problems and improvements leading to Rev 1 release.
#	10/28/93 -bk- Added .param file processing.
#	11/01/93 -bk- Added Pin_List tr_link processing for multiple Adapterboards;
#                 moved do_PIN_LIST subroutine from ev_bridge.pl to pin_list.pl.
#	11/17/93 -tt- Check to see if "other_stuff" exists before copying it
#	12/10/93 -tt- Made a change to the grep command that looks for "PATTERN"
#   94/03/01 -bk- Added .param and .lpv file processing if .fam file found in 
#                 directory.
#   94/04/13 -bk- Read contents of %include files found in .test files; Change
#                 Perl interpreter to /usr/bin/perl.
#	04/25/94 -tt- File updated to R4 - now named PascalBridge
# -------------------------------------------------------------------------

print "This version of ev_bridge is no longer maintained in R4 and beyond.\n";
print "Use PascalBridge instead.\n";
die;

# Locate the directory containing the .pl files and add it to the @INC array
$path = $0; $path =~ s,/[^/]*$,,;
push (@INC, join ('', $_, $path));
#d foreach $rec (@INC) { print "$rec\n"; }
require ('pat_file.pl'); require ('program_seq.pl'); require ('statements.pl');
require ('param_file.pl');  require ('pin_list.pl');
$/ = "\n";
$* = 0;

# -------------------------------------------------------------------------

$_ = join (' ', @ARGV);
(s/-f\s*(.*)//i) && ($files = $1);
(s/-n\s*(\d+)//) && ($num_vecs_to_scan = $1) || ($num_vecs_to_scan = 1000000);
(s/eva//i) && ($cmd_opt{'eva'}++);
(s/tso//i) && ($cmd_opt{'tso'}++);
(s/tsx//i) && ($cmd_opt{'tsx'}++);
(s/pa2//i) && ($cmd_opt{'pa2'}++);
(s/pso//i) && ($cmd_opt{'pso'}++);

($cmd_opt{'tsx'}) && die "Command option 'tsx' not yet available.\n";
($cmd_opt{'pa2'}) && die "Command option 'pa2' not yet available.\n";
if ((! %cmd_opt) || (/\w+/)) {
	print "Unrecognized command option'$_'\n";
	print "Command line options for Pascal bridge Rev 2:\n";
	print "\tev_bridge (tso) (pso) (eva) -f x.test x.pat -n 1000\n\n";
	print "\t\ttso => Create a .tso (TestStatementsOnly) from the selected .test files.\n";
	# print "\t\ttsx => Create a .tso using trace files from Pascal execution.\n";
	print "\t\tpso => Create a .pso (PatternSummaryOnly) file for the selected .pat files.\n";
	# print "\t\tpa2 => Create a .pa2 file for each of the .pat files.\n";
	print "\t\teva => Create a .eva file containing the AdapterBoard, Flow, etc.\n";
	print "\t\t-f  => Specify the files to be processed. Default is all or .fam.\n";
	print "\t\t-n  => Specify the number of vectors of each .pat file to scan.\n";
	die "\n";
}

if ($files) {                                               # -f option used on Bridge invocation
	while ($files =~ s/([\w\/\.]+\.TEST)//i) {
		push (@test_files, $1);
		## open (HEAD, "head -1 $1 |");
		open (HEAD, "grep -i \"^[ \t]*program[ \t]\" $1 |");
		if (<HEAD> =~ /^\s*PROGRAM\s*\w+;/i) {
			if ($main_program) { print "WARNING: Multiple main programs in this directory - $main_program\n"; }
			$main_program = @test_files[$#test_files];
		}
	}
	while ($files =~ s/([\w\/\.]+.PAT)//i) {
		($1 eq 'fmt.pat') && next;
		push (@pat_files, $1);
	}
	while ($files =~ s/([\w\/\.]+.TRACE)//i) { push (@trace_names, $1); }
	while ($files =~ s/([\w\/\.]+.PARAM)//i) { push (@param_files, $1); }   # Although there will be only 1 .param file for each test program.
	while ($files =~ s/([\w\/\.]+.LPV)//i)   { push (@lpv_files, $1); }
}

if (! scalar (@test_files)) {
	print "Looking for .fam file\n";	
	#? open (LS, "ls \"*.fam\" |") || die;	# look in current directory only
	open (LS, "find . -name \"*.fam\" -print |") || die;	# look in current and all sub directories
	## print $_;
	#? if  (<LS>) {
	while (<LS>) {
		$main_program = $_;
		$main_program =~ s/\n//;
		$main_program =~ s/\.fam/.test/;
		print "Opening ", $_, "\n";
		open (FAM, $_) || die "Couldn't open .fam file";
		$* = 1;
		$/ = "@@@@";
		$fam_data = <FAM>;
		## 5/12/93 while ($fam_data =~ s/(\/\/.*\.TEST)/__test__/i) {
		while ($fam_data =~ s/\b(\w+\.TEST)/__test__/i) {
			(@test_files[$#test_files] ne $1) && push (@test_files, $1);
		}
		if (! scalar (@pat_files)) {
			## 5/12/93 while ($fam_data =~ s/(\/\/.*\.PAT)/__pat__/i) {
			while ($fam_data =~ s/\b(\w+\.PAT)/__pat__/i) {
				($1 eq 'fmt.pat') && next;
				push (@pat_files, $1);
				}
			}
		if (! scalar(@lpv_files)) {
			while ($fam_data =~ s/\b(\w+\.LPV)/__lpv__/i) {
				push (@lpv_files, $1);
			}
		}
		last;	# terminate the while (<LS>) loop
	}
    if (! scalar (@param_files)) {
    	print "Looking for .param files\n";
    	open (FIND, "find . -name \"*.param\" -print |") || die;
    	while (<FIND>) {                                    # Although there will be only 1 .param file for each test program.
    		/(\w.*\.PARAM)/i;
    		push (@param_files, $1);
    	}
    }
	close LS; close FAM; close FIND;
}

if (! scalar (@test_files)) {
	print "Looking for .test files\n";
	open (FIND, "find . -name \"*.test\" -print |") || die;
	while (<FIND>) {
		/(\w.*\.test)/i;
		push (@test_files, $1);
		## open (HEAD, "head -1 $_ |");
		open (GREP, "grep -i \"^[ \t]*program[ \t]\" $1 |");
		#d (<GREP>) && print "Grep: '$_'\n";
		(<GREP>) && do {
			($main_program ne '') && print "WARNING: Multiple main programs in this directory - $main_program\n";
			$main_program = @test_files[$#test_files];
		};
	}
	if (! scalar (@pat_files)) {
		print "Looking for .pat files\n";
		open (FIND, "find . -name \"*.pat\" -print |") || die;
		while (<FIND>) {
			/(\w.*\.PAT)/i;
			($1 eq 'fmt.pat') && next;
			push (@pat_files, $1);
		}
	}
    if (! scalar (@param_files)) {
    	print "Looking for .param files\n";
    	open (FIND, "find . -name \"*.param\" -print |") || die;
    	while (<FIND>) {                                    # Although there will be only 1 .param file for each test program.
    		/(\w.*\.PARAM)/i;
    		push (@param_files, $1);
    	}
    }
	if (! scalar (@lpv_files)) {
		print "Looking for .lpv files\n";
		open (FIND, "find . -name \"*.lpv\" -print |") || die;
		while (<FIND>) {
			/(\w.*\.LPV)/i;
			push (@lpv_files, $1);
		}
	}
}
close FIND; close HEAD;

print "\nTEST files:\n";
foreach $test_files (@test_files) {
	if (-r $test_files) { print "\t", $test_files, "\n"; }
	else {
 		$test_files =~ s/\/+.*\///;	# remove leading pathname and try locally
		if (-r $test_files) { print "\t", $test_files, "\n"; }
		else { print "\t", $test_files, " - Unreadable\n"; }
	}
}
print "\nPAT files:\n";
foreach $pat_file (@pat_files) {
	if (-r $pat_file) { print "\t", $pat_file, "\n"; }
	else {
		$pat_file =~ s/\/+.*\///;	# remove leading pathname and try locally
		if (-r $pat_file) { print "\t", $pat_file, "\n"; }
		else { print "\t", $pat_file, " - Unreadable\n"; }
	}
}
print "\nPARAM files:\n";
foreach $param_file (@param_files) {                        # Although there will be only 1 .param file for each test program.
	if (-r $param_file) { print "\t", $param_file, "\n"; }
	else {
		$param_file =~ s/\/+.*\///; 	# remove leading pathname and try locally
		if (-r $param_file) { print "\t", $param_file, "\n"; }
		else { print "\t", $param_file, " - Unreadable\n"; }
	}
}
print "\nLPV files:\n";
foreach $lpv_file (@lpv_files) {
	if (-r $lpv_file) { print "\t", $lpv_file, "\n"; }
	else {
		$lpv_file =~ s/\/+.*\///;   	# remove leading pathname and try locally
		if (-r $lpv_file) { print "\t", $lpv_file, "\n"; }
		else { print "\t", $lpv_file, " - Unreadable\n"; }
	}
}

print "\nMain Program: $main_program\n";
	$eva_file = $main_program;
	$eva_file =~ s/\.test/.eva/i;
	$cmd_opt{'eva'} && do {
		open (EVA, ">$eva_file");
		print "New eva file being created: ", $eva_file, "\n";
	};
	&do_main_program;

# Process each one of the .test files and create a file containing only tester statements
if ($cmd_opt{'tso'}) {
	$tso_file = $main_program;
	$tso_file =~ s/\.test/.tso/i;	# tso = Test Statements Only
	open (TSO, ">$tso_file") || die "Couldn't open file $tso_file for output\n";
	foreach $test_files (@test_files) {
		(-r $test_files) && (&extract_test_statements ($test_files));
	}
	close TSO;
}

# Read in existing .pso files, if any
($pso_file = $main_program) && ($pso_file =~ s/\.test/.pso/i);   # pso = Pattern Summary Only
## if ($cmd_opt{'pso'} || $cmd_opt{'eva'}) {
($cmd_opt{'eva'}) && (-r $pso_file) && (&read_pso_file ($pso_file));

# Process each or the .pat files and create the .pso summary data
if ($cmd_opt{'pso'}) {
	foreach $pat_file (@pat_files) {
		if (-r $pat_file) {
			# print "Processing pattern: $pat_file\n";
			&do_pat_file ($pat_file);
		}
	}
	&write_pso_file ($pso_file);
}

if ($cmd_opt{'eva'}) {
	&create_pat_objects;
	$tso_file = $main_program;
	$tso_file =~ s/\.test/.tso/i;   # tso = Test Statements Only file
	&do_test_statements ($tso_file);
}

$cmd_opt{'eva'} && do {
	close EVA;
	(-r other_stuff) && exec "cat other_stuff >> $eva_file";
	};
print "\nDone\n";	# end of program

# -------------------------------------------------------------------------
# Read in the main program .TEST file and sanitize the data
# -------------------------------------------------------------------------
sub do_main_program {
open (TEST, $main_program) || die "Couldn't open the main program \.test file";

$/ = "__!!__";		# Cause entire file to be read in
$* = 1;			# enable multi line matching
$_ = <TEST>;		# read in the entire file
s/\(\*/{/g; s/\*\)/}/g;	# change (*comments*) into {comments}
s/\{[^\}]*\}//g;	# Delete all comments
### s/^%include[^\n]*\n//g;	# Remove all %includes (Note: Should really process them)

#   If %include, open named file and substitute file content for %include
while (s/^\s*%include\s*\'([^']+)\'\s*\;/temp_include/i) {
    open (INCLUDE, $1) || ((print "WARNING: Couldn't open %include file '$1'\n") && (s/temp_include//) && (next));
    #d print "--> include file: $1\n";
    $include_file = <INCLUDE>;
    $include_file =~ s/\(\*/{/g;                    # change (*comments*) into {comments}
    $include_file =~ s/\*\)/}/g;        
    $include_file =~ s/\{[^\}]*\}//g;               # Delete all comments
    s/temp_include/$include_file/;
    close (INCLUDE);
}

s/^\s*\n//g;		# Remove all blank lines
s/^\s*//g;		# Remove leading white space	
s/\t/ /g;		# Change all tabs to a single space
s/\n/\t/g;		# Temporarily change new lines to tabs, to allow search to work
$cmd_opt{'eva'} && print EVA 'enVision:"bl7:relx.y"; /* x.y */', "\n\n";

# -------------------------------------------------------------------------
# Separate the data blocks into arrays and call processing subroutine
# -------------------------------------------------------------------------
s/\t(PIN_LIST\b|PIN_GROUP\b|BIN_LIST\b|TEST_OPTIONS\b|TIME_SET_NAMES\b|PROGRAM_SEQ\b|PROCEDURE\b|VAR\b|CONST\b|TYPE\b|DEFINE\b)/__block__$1/gi;
s/end\./end.\t__block__/i;
s/__block__/__start__/;
while ( s/__block__/__end__/ ) {
	if ( /__start__PIN_LIST\b(.*)__end__/i ) { 
		$pin_list_data = $1;
		$pin_list_data =~ s/\t/\n/g;
		#d print "\n*** PIN LIST ***\n", $pin_list_data, "\n";
		&do_PIN_LIST;
		s/__start__/__done__/;
		s/__end__/__start__/;
	}
	elsif ( /__start__PIN_GROUP\b(.*)__end__/i ) { 
		$pin_group_data = $1;
		$pin_group_data =~ s/\t/\n/g;
		#d print "\n*** PIN GROUP ***\n", $pin_group_data, "\n";
		&do_pin_group;
		# Output the pin groups in .eva format
		if ($cmd_opt{'eva'}) {
			foreach $pg_name (keys(%pg_array)) {
				($symbol_table{$pg_name}++) && print "ERROR: Pin Group Symbol '$pg_name' is used multiple times\n";
				print EVA "PinGroup ", $pg_name, "{\n\tGroup = Expr { String = \"", $pg_array{$pg_name}, "\"; }\n}\n";
			}
		}
		s/__start__/__done__/;
		s/__end__/__start__/;
		!$cmd_opt{'eva'} && last;	# exit while loop if not creating the .eva file

        &do_param_extraction;       # Find another place for this call, right now, only called if PIN_GROUP

	}
	elsif ( /__start__BIN_LIST\b(.*)__end__/i ) { 
		$bin_list = $1;
		$bin_list =~ s/\t/\n/g;
		#d print "\n*** BIN LIST ***\n", $bin_list, "\n";
		s/__start__/__done__/;
		s/__end__/__start__/;
	}
	elsif ( /__start__TEST_OPTIONS\b(.*)__end__/i ) { 
		$test_options = $1;
		$test_options =~ s/\t/\n/g;
		#d print "\n*** TEST_OPTIONS ***\n", $test_options, "\n";
		s/__start__/__done__/;
		s/__end__/__start__/;
	}
	elsif ( /__start__TIME_SET_NAMES\b(.*)__end__/i ) { 
		$time_set_names = $1;
		$time_set_names =~ s/\t/\n/g;
		#d print "\n*** TIME_SET_NAMES ***\n", $time_set_names, "\n";
		s/__start__/__done__/;
		s/__end__/__start__/;
	}
	elsif ( /__start__PROGRAM_SEQ\b(.*)__end__/i ) { 
		$program_seq = $1;
		$program_seq =~ s/\t/\n/g;
		#d print "\n*** PROGRAM_SEQ ***\n", $program_seq, "\n";
		&do_program_seq;
		s/__start__/__done__/;
		s/__end__/__start__/;
	}
	else {
		#d print "\n*** UNDEFINED SECTION ***\n";
		s/__start__/__done__/;
		s/__end__/__start__/;
	}
}
}	# end sub do_main_program

# -------------------------------------------------------------------------
# Process the PIN_GROUP data
# Global Structure:
#	$pg_array
# -------------------------------------------------------------------------
sub do_pin_group {
	local ($rec, $pg_name, $sub_rec, $add, $name, @group_recs, @sub_recs, @sub_names);
	# Clean up the data
	$* = 1;					# allow searching over new lines
	$pin_group_data =~ s/\n//g;		# remove all new line characters
	$pin_group_data =~ s/\s*;\s*/;/g;	# remove all spaces at the beginning and end of each record
	
	# Create a record for each pin group to be defined
	@group_recs = split (/;/, $pin_group_data);
	foreach $rec (@group_recs) {
	
		# Get the name of the pin group to be formed
		# print "\n", $rec, "\n";
		if ($rec =~ s/\s*(\w+)\s*=\s*//) { $pg_name = $1; }
	 	else { next; }	# there is a formatting problem with this pin group, go to the next one
		$pg_name =~ s/(.*)/\L$1/;       # map to lower case
		$pg_array{$pg_name} = '';	# make sure that the group is empty
	
		# Create a sub record for each term that makes up the group
		$rec =~ s/([+-])/:$1/g;	# insert ':' before each term to facilitate the split
		@sub_recs = split (/:/, $rec);
		foreach $sub_rec (@sub_recs) {
			if (($sub_rec =~ s/([+-])//) && ($1 eq '-')) { $add = 0; }
			else { $add = 1; }
			$sub_rec =~ s/\s*//g;
			# print $add, $sub_rec, "\n";
	
			# Process pin set
			if ($sub_rec =~ s/\s*[\[\]]//g) {
				$sub_rec =~ s/(.*)/\U$1/;       # map to upper case
				# print $pg_name, "-SET ", $add;
				@sub_names = split (/,/, $sub_rec);
			}
	
			# Process pin group
			else {
				$sub_rec =~ s/(.*)/\L$1/;       # map to lower case
				# print $pg_name, "-GROUP ", $add;
				@sub_names = split (/:/, $pg_array{$sub_rec});
			}
	
			# Either add or delete name from the group being formed
			foreach $name (@sub_names) {
				# print "\t",  $name;
				if ($add) { $pg_array{$pg_name} = join (':', $pg_array{$pg_name}, $name); }
				else { $pg_array{$pg_name} =~ s/$name//; }
			}
			# print "\n";
		}
		$pg_array{$pg_name} =~ s/::+/:/g;	# Remove extra colons
		$pg_array{$pg_name} =~ s/^://;		# Remove leading colons
		$pg_array{$pg_name} =~ s/:/+/g;		# Change colons to '+' as required in .eva syntax
	}
	#d print "\nPin Groups:\n";
	#d foreach $pg_name (keys(%pg_array)) { print $pg_name, "='", $pg_array{$pg_name}, "'\n"; }
	#d foreach $pg_name (keys(%pg_array)) { print $pg_name, ', '; } print "\n";
	
} # sub do_pin_group

