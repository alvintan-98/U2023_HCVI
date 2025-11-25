# *SCCS = "@(#) 5/28/93 7.1 pre_pat.pl LTX"
# -------------------------------------------------------------------------
# File name: pre_pat.pl
# Main program module: Stand alone module
# Purpose: To process a Pascal (.pat) file and change all references to absolute
#	addresses to labels. The algorithm is simply to pre-pend an '_' character
#	to every reference. Affected syntax is:
#		1) All numeric references on JSR, JMP, LDAL, LDAU, LAA micro instructions
#		2) All unlabeled vectors in a TIMING_PATTERN
#		3) All numeric Global Time Set references
#		4) All numeric Waveform Vector references
# History:
#       05/26/93 -tt- Original program derived from bridge/pat_file.pl
# -------------------------------------------------------------------------

if ($ARGV[0] eq '') {
	print "Command: pre_pat file-name <-nobak>\n\n";
	print "\tpre_pat = Pascal pattern conversion from absolute references to labels (_#).\n";
	print "\tfile-name = name of file to be converted.\n";
	print "\t-nobak = optional parameter to cause original file to be deleted\n";
	print "\telse, original will be saved with extension .bak.\n";
}
$bak_file = $new_file = $pat_file = @ARGV[0];
$new_file .= '.new';
$bak_file .= '.bak';
print "\nProcessing the Pattern File: $pat_file\n";
open (PAT_FILE, $pat_file) || die "couldn't open source file: $pat_file \n";
open (NEW_FILE, ">$new_file") || die "couldn't open destination file: $new_file \n";

$/ = "\n";	# Read file line by line
$line_buf = <PAT_FILE>;
while ($line_buf !~ /^\s*(CONTROL_PATTERN|DATA_PATTERN|APG_PATTERN|TIMING_PATTERN)/i) {
	print (NEW_FILE $line_buf);
	$line_buf = <PAT_FILE>;
}
while (($line_buf !~ /\bEND\s*\./i) && (!eof PAT_FILE)) {
        if (($line_buf =~ /DATA_PATTERN/i) && ($line_buf =~ /\w+\s*(\w+)/)) {
                $pat_name = "\U$1";
                print "\nPattern File: $pat_file, Pattern: $pat_name\n";
		print (NEW_FILE $line_buf); $line_buf = '';
                ($pat_list{$pat_name}) && ($aliases{$pat_name} = '');
                $pat_list{$pat_name} = $super_pat_name;
                &do_pattern;
        }
        elsif (($line_buf =~ /CONTROL_PATTERN/i) && ($line_buf =~ /\w+\s*(\w+)/)) {
                $pat_name = "\U$1";
                print "\nPattern File: $pat_file, Pattern: $pat_name\n";
		print (NEW_FILE $line_buf); $line_buf = '';
                ($pat_list{$pat_name}) && ($aliases{$pat_name} = '');
                $pat_list{$pat_name} = $super_pat_name;
                &do_pattern;
        }
        elsif (($line_buf =~ /(TIMING_PATTERN)/i) && ($line_buf =~ /\w+\s*(\w+)/)) {
                $pat_name = "\U$1";
                print "\nTiming Pattern File: $pat_file, Pattern: $pat_name\n";
		($line_buf =~ /,.*,\s*(\d+)\b/) && ($origin = $1);
		print (NEW_FILE $line_buf); $line_buf = '';
                &do_timing_pattern ($origin);
        }
        else {
                while (($line_buf !~ /(_PATTERN|\bEND\.)/i) && (!eof PAT_FILE)) {
			print (NEW_FILE $line_buf);
                        $line_buf = <PAT_FILE>;
                }
        }
}
print (NEW_FILE "end.\n");
close (NEW_FILE); close (PAT_FILE);

($ARGV[1] eq '-nobak') && (system "\rm -f $pat_file") || (system "mv $pat_file $bak_file");
system "mv $new_file $pat_file";
print "Done.\n";

# ------------------------------------------------------------------------
sub do_pattern {
local ($line_buf, $buffer, @labels, @comments, $vector, $vec_num, $micro, $references);
while (($line_buf !~ /\bEND\s*;/i) && (!eof PAT_FILE)) {
	#d ($index++ < 20) && (print $line_buf);
	$line_buf = <PAT_FILE>;
	$buffer .= $line_buf;

	# Remove (*comments*) - Note: delimiters changed from (* to {, and *) to }
	if ($buffer =~ s/\(\*/{/) {
		$buffer =~ s/\*\)/}/;
		while (($buffer !~ s/{[^{]*}//) || ($buffer =~ /{/)) {
			$line_buf = <PAT_FILE>;
			$line_buf =~ s/\(\*/{/g; $line_buf =~ s/\*\)/}/g;
			$buffer .= $line_buf;
		}
	}

	# Process labels
	while ($buffer =~ s/(\b\w+[:#]+)//) {
		push (@labels, $1);
	}

	# Process comments
	while ($buffer =~ /{/) {
		($buffer =~ s/{([^}]*)}//) && (push(@comments, $1))
		|| (($line_buf = <PAT_FILE>) && ($buffer .= $line_buf));
	}

	# Process vector
	if ($buffer =~ s/(\*[^\*]*\*)//) {
		$vector = $1;
		(++$vec_num %1000 == 0) && (print "Vector Number: $vec_num\n");	# status message
		$buffer =~ s/[\s\n]+/ /g;
		($buffer =~ s/,(.*)$//) && ($micro = $1) && ($micro =~ s/(JMP|JSR|LDAL|LDAU|LAA)\s*[^_](\d+)/$1 _$2/i);
		$references = $buffer; $buffer = '';
		while ($references =~ s/\s*\b(\d+)/ _$1/) {}	# Change numbered references into '_#'

		# Vector complete, now generate code
		if (scalar(@labels)) {
			while (scalar(@labels)) { print NEW_FILE shift(@labels), ' '; }
			print NEW_FILE "\n";
		}
		print NEW_FILE $vector, $references;
		($micro ne '') && (print NEW_FILE ",$micro") && ($micro = '');
		while (scalar(@comments)) { print NEW_FILE '{', shift(@comments), '}'; }
		print NEW_FILE "\n";
	}
}
print NEW_FILE "end;";
while (scalar(@comments)) { print NEW_FILE '{', shift(@comments), '}'; }
print NEW_FILE "\n";

}	# end of sub do_pattern

# ------------------------------------------------------------------------
sub do_timing_pattern {
local ($loc) = @_;
local ($line_buf, $index, $new_vec);
print "$pat_name\n";
while (($line_buf !~ /\bEND\s*;/i) && (!eof PAT_FILE)) {
	($index++ < 20) && (print $line_buf);
	$line_buf = <PAT_FILE>;
	($new_vec) && ($line_buf =~ /\w+:.*\[/) && ($new_vec = 0);		# label already exists
	($new_vec) && ($line_buf =~ s/^([^:]*\[)/_$loc:$1/) && ($new_vec = 0);	# make a label
	($line_buf =~ /;/) && $loc++ && $new_vec++;
	print NEW_FILE $line_buf;
}
}	# end of sub do_timing_pattern



