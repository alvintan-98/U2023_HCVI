#!/usr/bin/perl

# *SCCS = "@(#) 2/2/93 7.1 test2eva.pl LTX"

# -------------------------------------------------------------------------
# File name: test2eva.pl
# Purpose: To create an enVision .eva file from a Pascal .test file
# History:
#       12/03/92 -tt- Original program
#	12/11/92 -tt- Added Pin Group processing
#	12/14/92 -tt- Added front end search for files to be processed
#	12/30/92 -tt- Added Program_Seq and Bin_List processing
# -------------------------------------------------------------------------

# Locate the directory containing the .pl files and add it to the @INC array
open (CMD, "cd; pwd |") || die;
$_ = <CMD>;
s/\n//;
push (@INC, join ('', $_, '/bin'));
close CMD;
require ('program_seq.pl');

$/ = "\n";
$* = 0;
print "Looking for .fam file\n";	
#? open (LS, "ls \"*.fam\" |") || die;	# look in current directory only
open (LS, "find . -name \"*.fam\" -print |") || die;	# look in current and all sub directories
## print $_;
#? if  (<LS>) {
while (<LS>) {
	$main_program = $_;
	$main_program =~ s/\.fam/.test/;
	print "Opening ", $_, "\n";
	open (FAM, $_) || die "Couldn't open .fam file";
	$* = 1;
	$/ = "@@@@";
	$fam_data = <FAM>;
	while ($fam_data =~ s/(\/\/.*\.TEST)/__test__/i) {
		push (@test_names, $1);
	}
	while ($fam_data =~ s/(\/\/.*\.PAT)/__pat__/i) {
		push (@pat_names, $1);
		}
	last;	# terminate the while loop
}
close LS; close FAM;

if (! scalar (@test_names)) {
	print "Looking for .test files\n";
	open (FIND, "find . -name \"*.test\" -print |") || die;
	while (<FIND>) {
		/(\w.*\.test)/i;
		push (@test_names, $1);
		open (HEAD, "head -1 $_ |");
		if (<HEAD> =~ /^\s*PROGRAM/i) {
			if ($main_program) { print "WARNING: Multiple main programs in this directory\n"; }
			$main_program = @test_names[$#test_names];
		}
	}
	print "Looking for .pat files\n";
	open (FIND, "find . -name \"*.pat\" -print |") || die;
	while (<FIND>) {
		/(\w.*\.pat)/i;
		push (@pat_names, $1);
	}
}
close FIND; close HEAD;

print "Main program: ", $main_program, "\n";
$eva_file = $main_program;
$eva_file =~ s/\.test/.eva/i;
open (EVA, ">$eva_file");
print "New eva file being created: ", $eva_file, "\n";
print "\nTEST files:\n";
foreach $test_name (@test_names) {
	if (-r $test_name) { print "\t", $test_name, "\n"; }
	else {
		$test_name =~ s/\/+.*\///;	# remove leading pathname and try locally
		if (-r $test_name) { print "\t", $test_name, "\n"; }
		else { print "\t", $test_name, " - Unreadable\n"; }
	}
}
print "\nPAT files:\n";
foreach $pat_name (@pat_names) {
	if (-r $pat_name) { print "\t", $pat_name, "\n"; }
	else {
		$pat_name =~ s/\/+.*\///;	# remove leading pathname and try locally
		if (-r $pat_name) { print "\t", $pat_name, "\n"; }
		else { print "\t", $pat_name, " - Unreadable\n"; }
	}
}

# -------------------------------------------------------------------------
# Read in the main program .TEST file and sanitize the data
# -------------------------------------------------------------------------
open (TEST, $main_program) || die "Couldn't open the main program \.test file";

$/ = "__!!__";		# Cause entire file to be read in
$* = 1;			# enable multi line matching
$_ = <TEST>;		# read in the entire file
s/\{[^\}]*\}//g;	# Delete all comments
s/^\s*\n//g;		# Remove all blank lines
s/^\s*//g;		# Remove leading white space	
s/\t/ /g;		# Change all tabs to a single space
s/\n/\t/g;		# Temporarily change new lines to tabs, to allow search to work
print EVA 'enVision:"bl7:relx.y"; /* x.y */', "\n\n";

# -------------------------------------------------------------------------
# Separate the data blocks into arrays and call processing subroutine
# -------------------------------------------------------------------------
s/\t(PIN_LIST\b|PIN_GROUP\b|BIN_LIST\b|TEST_OPTIONS\b|TIME_SET_NAMES\b|PROGRAM_SEQ\b|PROCEDURE\b|VAR\b|CONST\b|TYPE\b)/__block__$1/gi;
s/end\./end.\t__block__/;
s/__block__/__start__/;
while ( s/__block__/__end__/ ) {
	if ( /__start__PIN_LIST\b(.*)__end__/i ) { 
		$pin_list_data = $1;
		$pin_list_data =~ s/\t/\n/g;
		#d print "\n*** PIN LIST ***\n", $pin_list_data, "\n";
		&do_pin_list;
		s/__start__/__done__/;
		s/__end__/__start__/;
	}
	elsif ( /__start__PIN_GROUP\b(.*)__end__/i ) { 
		$pin_group_data = $1;
		$pin_group_data =~ s/\t/\n/g;
		#d print "\n*** PIN GROUP ***\n", $pin_group_data, "\n";
		&do_pin_group;
		s/__start__/__done__/;
		s/__end__/__start__/;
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
print "\nDone\n";

# -------------------------------------------------------------------------
# Process the PIN_LIST data, creating pin type and adapterboard objects
# -------------------------------------------------------------------------
sub do_pin_list {
	local ($pin_rec, @pin_recs, $pin_name, $tester_ch, $pin_ppid, $pin_function,
	$pin_type, $pin_types, @records, @records, $num_pins, $xy_size,
	$x, $y, $pin_index);
	# clean up the data
	$pin_list_data =~ s/=\s*,/__def__/g;	# Place key word for blank pin numbers
	$pin_list_data =~ s/,\s*,/__def__/g;	# Place key work for blank ppids
	$pin_list_data =~ s/[=,]//g;		# Remove all '=' and ',' characters
	$pin_list_data =~ s/\n//g;		# Delete all new lines characters
	$pin_list_data =~ s/;\s*/;/g;	# Delete all spaces after the semi-colon
	$pin_list_data =~ s/^\s*//g;		# Delete all leading spaces

	# print "\n*** PIN LIST ***\n", $pin_list_data, "\n";
	
	@pin_recs = split (/;/, $pin_list_data);

	# print "\n*** PIN LIST BY ELEMENT - UNSORTED  ***\n";
	foreach $pin_rec (@pin_recs) {
		$pin_rec =~ s/(.*)/\U$1/;	# map to upper case
	       	# print $pin_rec, "\n";
		$num_pins++;
        	($pin_name, $tester_ch, $pin_ppid, $pin_function) = split (/\s+/, $pin_rec);
        	while (length ($pin_ppid) < 3) { $pin_ppid =~ s/^/0/; }
		if ($pin_function =~ /(PS\d|GND|PL|PLPS\d)/i) {
			$tester_ch = $pin_function;
			$pin_function = 'P';
			}
		$pin_types{$pin_function}++;
        	push (@records, "$pin_ppid:$pin_name:$tester_ch:$pin_function");
        }

	$xy_size = int (sqrt ($num_pins));
	# print "Num pins: ", $num_pins, "   xy_size: ", $xy_size, "\n";
	@records = sort (@records);

	print "\nPin List: ", scalar(@records), "\n";
	#d foreach $record (@records) { print $record, "\n"; }
	foreach $record (@records) {$record =~ /:([^:]*):/; print $1, ', '; } print "\n";

	# Create the pin objects
	$adapter_board_name = 'ADAPTER_BOARD';
	print EVA 'AdapterBoard ', $adapter_board_name, " \{\n";
	foreach $record (@records) {
		$x = ($pin_index % $xy_size)*120 + 120;
		$y = int($pin_index / $xy_size)*120 + 120;
		($pin_ppid, $pin_name, $tester_ch, $pin_type) = split (/:/, $record);
		print EVA "\tPin \{ Name = ", $pin_name, "; ";
		if (! ($tester_ch =~ /__def__/)) { print EVA "TesterCh = ", $tester_ch, "; "; }
		print EVA "Ppid = \"", $pin_ppid, "\"; ";
		print EVA "XCoord = (", $x, ",", $y, "); ";
		print EVA "Shape = 16; ";
		print EVA "PinType = Type_", $pin_type, "; ";
		print EVA "\}\n";
		$pin_index++;
	}
	print EVA "\}\n\n";

	# Create the pin types objects
	foreach $key (keys (%pin_types)) {
		print EVA "PinType Type_", $key, " \{\n";
		if ($key =~ /I/i) {
			print EVA "\tDirection = Input; \n";
			print EVA "\tMode = NoTerm;\n";
			print EVA "\tType = Norm;\n";
		}
		if ($key =~ /O/i) {
                        print EVA "\tDirection = Output; \n";
                        print EVA "\tMode = NoTerm;\n";
                        print EVA "\tType = Norm;\n";
		}
		if ($key =~ /B/i) {
                        print EVA "\tDirection = Bidirect; \n";
                        print EVA "\tMode = NoTerm;\n";
                        print EVA "\tType = Norm;\n";
		}
		if ($key =~ /P/i) {
                        print EVA "\tDirection = Input; \n";
                        print EVA "\tMode = NoTerm;\n";
                        print EVA "\tType = Pwr;\n";
		}
		if ($key =~ /E/i) {
                        print EVA "\tDirection = Input; \n";
                        print EVA "\tMode = NoTerm;\n";
                        print EVA "\tType = Res;\n";
		}
		if ($key =~ /[IOB]M/i) {
			print EVA "\tMux = True;\n";
		}
		else {
			print EVA "\tMux = False;\n";
		}
		print EVA "}\n\n";
	}

}

# -------------------------------------------------------------------------
# Process the PIN_GROUP data
# -------------------------------------------------------------------------
sub do_pin_group {
	local ($rec, $pg_name, $sub_rec, $add, $pg_array, $name, @group_recs, @sub_recs, @sub_names);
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
	print "\nPin Groups:\n";
	#d foreach $pg_name (keys(%pg_array)) { print $pg_name, "='", $pg_array{$pg_name}, "'\n"; }
	foreach $pg_name (keys(%pg_array)) { print $pg_name, ', '; } print "\n";
	
	# Output the pin groups in .eva format
	foreach $pg_name (keys(%pg_array)) {
		print EVA "PinGroup ", $pg_name, "{\n\tGroup = Expr { String = \"", $pg_array{$pg_name}, "\"; }\n}\n";
	}
} # sub do_pin_group

# -------------------------------------------------------------------------
#
# -------------------------------------------------------------------------
