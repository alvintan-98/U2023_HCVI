#static char *SCCS = "@(#) 8/5/94 8.12 pat_file.pl LTX";
# -------------------------------------------------------------------------
# File name: pat_file.pl
# Main program module: PascalBridge.pl
# Purpose: Process the pattern vectors from a .PAT file
# History:
#   02/09/93 -tt- Original program
#	05/24/93 -tt- Many changes in checkout for Rev 1.
#	10/30/93 -tt- Changed to derive super pattern name from com_wcm field
#	12/10/93 -tt- Made the check for "END;" more stringent
#	03/01/94 -wmk-  Allow minimum number of characters (8) for FORMAT compare mode arguments.  
#	05/03/94 -tt- Modified for R4.
#   06/13/94 -wmk-  Remove SuperPattern creation. Write/read ExternalRefs to/from PSO file.
#   07/30/94 -wmk-  Process Timing_Symbols; add default WFT (_0), if missing; map HEADER signal
#                   names to upper case.
#   08/05/94 -wmk-  Map microcode to upper case.
#
# -------------------------------------------------------------------------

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

# --------------------------------- do_pat_file  ---------------------------------
sub do_pat_file {
local ($pat_file) = @_;
# local ($pat_file, $group) = @_;
local (
	$timing_pat_name,                           # name of timing pattern (null if no timing pattern)
	$header,
	$formats,
	$pat_name,
	$pat_type,
	@signal_list
);
$; = "\t";                                      # separator for multidimension arrays
while ($pat_file =~ s/\$(\w+)/$ENV{$1}/) {}     # evaluate environment variables ($)
#d print "File name: $pat_file\n";
$/ = "\n";                                      # Use new line as the line delimitor
open (PAT_FILE, $pat_file) || die "couldn't open pattern file: $pat_file \n";
do {$_ = &get_line;} while (!(/^\s*header/i));

# Read in the HEADER
while (!(/^\s*format/i)) {
	$header .= $_;
	$_ = &get_line;
}
$header =~ s/\(\*/{/g; $header =~ s/\*\)/}/g;	# change (*comments*) to {comments}
while ( $header =~ s/{[^{]*}// ) {};		    # remove {comments}
#d print "Header: $header\n";
($header =~ /HEADER([^;]*);/) && ($sig_order = $1);
$sig_order =~ s/[\s%]*//g;                      # remove spaces and %
$sig_order =~ s/(.*)/\U$1/;                     # map to upper case
@signal_list = split (/,/, $sig_order);

# Read in the FORMATS
while (!(/^\s*(data_pattern|control_pattern|timing_pattern|waveform_pattern|timing_symbols)/i)) {
	$formats .= $_;
	$_ = &get_line;
}
$formats =~ s/\(\*/{/g; $formats =~ s/\*\)/}/g;	# change (*comments*) to {comments}
while ( $formats =~ s/{[^{]*}// ) {};		    # remove { comments }
#d print "Formats: $formats\n";
&do_formats ($formats);

    # Process the TIMING_SYMBOLS statement in the pattern file
    $buffer = '';
    while (!(/^\s*(data_pattern|control_pattern|timing_pattern|waveform_pattern|format)/i)) {
        $buffer .= $_;
        $_ = &get_line;
    }
    $timing_symbol_block = $buffer;
    $timing_symbol_block =~ s/\(\*/{/g;                 # change (*comments*) to {comments}
    $timing_symbol_block =~ s/\*\)/}/g;                 
    while ( $timing_symbol_block =~ s/{[^{]*}// ) {};   # remove { comments }
    $timing_symbol_block =~ s/(TIMING_SYMBOLS|END;|\n|\s+)//ig;     # remove everything but symbol data

# Create a separate .evo file for each of the patterns
    while (!(/end\./i)) {
        while (/{/) { (s/\{[^\{]*\}//) || ($_ .= &get_line); }
        while ($_ !~ /;/) { $_ .= &get_line; }
        $pat_type = (s/\{\s*Base\s*\}//i) ? 'Base' : '';
        (/\s*(\w+pattern)\s*(\w+)/i) || &terminate ("Bad pattern in $pat_file.\n");
        $pat_name = "\U$2";
        ($pat_type ne 'Base') && ($pat_type = $1);

        ((/,.*,\s*([a-zA-Z]\w*)/) && ($pattern_group = "\U$1")) || ($pattern_group = $pat_name);    # PatternGroup name = pattern name unless User puts a name in the WCM origin field
        print "\nPattern File: $pat_file,  Pattern: $pat_name,  PatternGroup: $pattern_group\n";
        $pattern_group = $pattern_group . "PatGrp";

        if ($pat_type =~ /TIMING_PATTERN/i) {
            $timing_pat_name = $pat_name;
            &do_timing_pattern ($timing_pat_name);
	    }
        else {
            $pat_list{$pat_name} = $pattern_group;
            $pat_sig_order{$pattern_group} = $sig_order;
            $evo_file_name = $pat_name . '.evo';
            #d print "$pat_type, $pat_name, $evo_file_name\n";
            $pat_type =~ s/CONTROL_PATTERN/Cpm/i;
            $pat_type =~ s/DATA_PATTERN/Dpm/i;
            while ($evo_file_name =~ s/\$(\w+)/$ENV{$1}/) {}     # evaluate environment variables ($)
            open (NEW_FILE, ">$evo_file_name") || &terminate ("couldn't open destination file: $evo_file_name\n");
            #d print "Creating evo file: $pat_name\n";
            &do_pattern ($pat_name, $pattern_group, $pat_type);
            close (NEW_FILE);

            #d print "$pat_name::$pattern_group::SH$SigHeadNum\n";
            $pat_info{$pat_name} = join (':', $pattern_group, "SH$SigHeadNum");
            $format_info{$pat_name} = $format_data; 
        }
        $_ = '';
        while (!(/(data_pattern|control_pattern|timing_pattern|waveform_pattern|end\.)/i)) {
            $_ = &get_line;
        }
    }
    close (PAT_FILE);
}   # end do_pat_file

#R3 sub do_pat_file {
#R3 local ($file_name) = @_;
#R3 local ($buffer, $signal, $line_buf, @signal_list, $pat_name, $in_include, $sig_order);
#R3 $; = "\t";	# separator for multidimension arrays
#R3 
#R3 print "\nProcessing the Pattern File: $file_name\n";
#R3 while ($file_name =~ s/\$(\w+)/$ENV{$1}/) {}     # evaluate environment variables ($)
#R3 open (PAT_FILE, $file_name) || die "couldn't open source file: $file_name \n";
#R3 $pat_path = $file_name;
#R3 ## ($pat_path =~ s/(\w+).pat//) && ($super_pat_name = $1);	# extract the name part
#R3 $pat_path =~ s/(\w+).pat//;	# remove the name part
#R3 ($pat_path eq '') && ($pat_path = $ENV{'PWD'});
#R3 $/ = "\n";
#R3 
#R3 ######################## The following lines were commented out in the PascalBridge version ???
#R3 while ($buffer !~ /^\s*(CONTROL_PATTERN|DATA_PATTERN|APG_PATTERN|TIMING_PATTERN)/i) {
#R3 	$buffer .= &get_line;
#R3 }
#R3 $buffer =~ s/\n//g;
#R3 $buffer =~ s/\(\*/{/g; $buffer =~ s/\*\)/}/g; $buffer =~ s/{[^}]*}//g;	# remove comments
#R3 #d print 'Preamble: ', $buffer, "\n";
#R3 
#R3 $buffer =~ s/\s*PATTERN[^;]*;//;
#R3 
#R3 # Process the pin HEADER part of the pattern
#R3 $buffer =~ s/HEADER\s*([^;]*);//i;	# extract the pin header
#R3 $sig_order = $1;
#R3 $sig_order =~ s/[ %]*//g;  # remove spaces and %
#R3 $sig_order =~ s/(.*)/\U$1/;	# map to upper case
#R3 @signal_list = split (/,/, $sig_order);
#R3 #d print "Signals:\n"; foreach $signal (@signal_list) { print "\t$signal\n"; }
#R3 ######################## End of where lines were commented out ???
#R3 
#R3 # Process the FORMAT statements in the pattern
#R3 ## %format = ();	# delete existing format info
#R3 while ($buffer =~ s/\bFORMAT\b\s*([^;]*);//i) {
#R3 	$format_rec = $1;
#R3 	#d print "\t$format_rec\n";
#R3 	$format_rec =~ s/\s*//g;		# remove all spaces
#R3     $format_rec =~ s/ACTIVE_E\w*/ACTIVE_EDGE/i;     # && print "changing AE\n";
#R3     $format_rec =~ s/ACTIVE_W\w*/ACTIVE_WINDOW/i;   # && print "changing AW\n";
#R3     $format_rec =~ s/FLOAT_WI\w*/FLOAT_WINDOW/i;    # && print "changing FW\n";
#R3 	$format_rec =~ s/^(.+)=//;		# extract the alias string
#R3 	$alias = $1;
#R3 	$alias =~ /(.)\/?(.?)/ && ($alias_a = $1, $alias_b = $2);
#R3 	$format_rec =~ s/(.*)/\U$1,STATE/;	# map to upper case and append ',STATE'
#R3 	if ($alias_a ne '') {
#R3 		$alias_pair{$alias_a} = $alias;
#R3 		($format{$alias_a} != '')
#R3 		&& ($format{$alias_a} != $format_rec)
#R3 		&& print "WARNING: Redefining alias '$alias_a'\n";
#R3 		$format_rec =~ s/STATE/LO/;
#R3 		$format{$alias_a} = $format_rec;
#R3 	}
#R3 	if ($alias_b ne '') {
#R3 		$alias_pair{$alias_b} = $alias;
#R3 		($format{$alias_b} != '')
#R3 		&& ($format{$alias_b} != $format_rec)
#R3 		&& print "WARNING: Redefining alias '$alias_b'\n";
#R3 
#R3 
#R3 		$format_rec =~ s/(,STATE|,LO)/,HI/;
#R3 
#R3 
#R3 #		$format_rec =~ s/(STATE|LO)/HI/;
#R3 		$format{$alias_b} = $format_rec;
#R3 	}
#R3 	$alias =~ /(.)\*(\d+)/ && ($alias_pair{"\l$1"}=$1);	# define the lower case alias for hex formats
#R3 }
#R3 print "Formats:\n";
#R3 foreach $key (sort keys (%format)) { print "\t$key\t", $format{$key}, "\n"; }
#R3 
#R3 # Process the TIMING_SYMBOLS statements in the pattern
#R3 $buffer =~ s/END\s*;/\n/ig;	# change END; to \n
#R3 $buffer =~ s/TIMING_SYMBOLS\s*([^\n]*)\n//i;      # extract the pin header
#R3 if ($1 ne '') {
#R3 	$timing_symbol_block = $1;
#R3 	$timing_symbol_block =~ s/ *//g;
#R3 ##	The following code has moved to statements.pl
#R3 ##	@timing_symbol_recs = split (/;/, $timing_symbol_block);
#R3 ## 	foreach $timing_symbol_rec (@timing_symbol_recs) {
#R3 ## 		#d print "$timing_symbol_rec\n";
#R3 ## 		($timing_symbol_rec =~ /(.)=(\d*)/) || (die "Timing Symbol syntax error");
#R3 ## 		$timing_symbols{$1} = $2;
#R3 ## 	}
#R3 }
#R3 
#R3 #d ($buffer ne '') && (print "Left over stuff:\n$buffer\n");
#R3 
#R3 while (($line_buf !~ /\bEND\s*\./i) && (!eof(PAT_FILE))) {
#R3 	if (($line_buf =~ /(CONTROL_PATTERN|DATA_PATTERN)/i) && ($line_buf =~ /\w+\s+(\w+)/)) {
#R3 		$pat_name = "\U$1";
#R3 		($line_buf =~ /,.*,\s*(\D\w*)/) && ($super_pat_name = $1) || ($super_pat_name = $pat_name);
#R3 		print "\nPattern File: $file_name, Pattern: $pat_name, SuperPattern: $super_pat_name\n";
#R3 		## ($pat_list{$pat_name}) && ($aliases{$pat_name} = '');
#R3 		$pat_list{$pat_name} = $super_pat_name;
#R3 		$pat_sig_order{$super_pat_name} = $sig_order;
#R3 		&do_pattern;
#R3 	}
#R3 	elsif (($line_buf =~ /(TIMING_PATTERN)/i) && ($line_buf =~ /\w+\s*(\w+)/)) {
#R3 		$pat_name = "\U$1";
#R3 		print "\nTiming Pattern File: $file_name, Pattern: $pat_name\n";
#R3 		&do_timing_pattern;
#R3 	}
#R3 	else {
#R3 		while ($line_buf !~ /\bEND\s*;/i) { &get_line; }
#R3 		while ($line_buf !~ /\b(CONTROL_PATTERN|DATA_PATTERN|TIMING_PATTERN|END\.)/i) {
#R3 			&get_line;
#R3 		}
#R3 	}
#R3 }
#R3 close (PAT_FILE);
#R3 } # end of sub do_pat_file

# --------------------------------- do_formats ---------------------------------
# Process the FORMAT statements in the pattern
sub do_formats {
local ($formats) = @_;
while ($formats =~ s/\bFORMAT\b\s*([^;]*);//i) {
	$format_rec = $1;
	#d print "\t$format_rec\n";
	$format_rec =~ s/\s*//g;		# remove all spaces
    $format_rec =~ s/ACTIVE_E\w*/ACTIVE_EDGE/i;     # && print "changing AE\n";
    $format_rec =~ s/ACTIVE_W\w*/ACTIVE_WINDOW/i;   # && print "changing AW\n";
    $format_rec =~ s/FLOAT_WI\w*/FLOAT_WINDOW/i;    # && print "changing FW\n";
	$format_rec =~ s/^(.+)=//;		# extract the alias string
	$alias = $1;
#	$alias =~ /(.)\*(\d+)/ && ($alias = "\l$1\/$1");        # if hex formats, define the lower case alias
	$alias =~ /(.)\/?(.?)/ && ($alias_a = $1, $alias_b = $2);
	$format_rec =~ s/(.*)/\U$1,STATE/;	# map to upper case and append ',STATE'
	if ($alias_a ne '') {
		$alias_pair{$alias_a} = $alias;
		($format{$alias_a} != '')
		&& ($format{$alias_a} != $format_rec)
		&& print "WARNING: Redefining alias '$alias_a'\n";
		$format_rec =~ s/STATE/LO/;
		$format{$alias_a} = $format_rec;
	}
	if ($alias_b ne '') {
		$alias_pair{$alias_b} = $alias;
		($format{$alias_b} != '')
		&& ($format{$alias_b} != $format_rec)
		&& print "WARNING: Redefining alias '$alias_b'\n";


		$format_rec =~ s/(,STATE|,LO)/,HI/;


#		$format_rec =~ s/(STATE|LO)/HI/;
		$format{$alias_b} = $format_rec;
	}
	$alias =~ /(.)\*(\d+)/ && ($alias_pair{"\l$1"}=$1);	# define the lower case alias for hex formats
}
print "Formats:\n";
foreach $key (sort keys (%format)) { print "\t$key\t", $format{$key}, "\n"; }

    $format_data = '';
    foreach $key (sort keys (%format)) {
        $format_data .= "$key ".$format{$key}."\t";
    }
    $formats .= "\n";
} # end do_formats

# --------------------------------- do_pattern  ---------------------------------
#R3 sub do_pattern {
#R3 local ($vcfs, $pat_aliases, %pat_aliases, $vec_num);
#R3 ## %pat_aliases = split (/;/, $aliases{$super_pat_name});
#R3 foreach $key (split (/;/, $aliases{$super_pat_name})) { $pat_aliases{$key} ++; }
#R3 $buffer = '';
#R3 while ($line_buf !~ /\bEND\s*;/i) {
#R3 	#d ($index++ < 20) && (print $line_buf);
#R3 	&get_line;
#R3 	$buffer .= $line_buf;
#R3 	$buffer =~ s/\(\*[^*]*\*\)//g;		# remove (*comments*)
#R3 	$buffer =~ s/{[^}]*}//g;		# remove {comments}
#R3 	while ($buffer =~ s/(\w+[^:#\*]*)[:#]//) {	# search for label and remove
#R3 		$pat_label{$1}=$pat_name;
#R3 	}
#R3 	$buffer =~ s/^[^\*]*//;			# delete up to the leading deliminator
#R3 	if ($buffer =~ s/\*([^\*]*)\*//) {	# extract vector
#R3 		$current_vec = $1;
#R3 		(++$vec_num == $num_vecs_to_scan) && (close (PAT_FILE))
#R3 		&& (print "Bypassing remaining vectors\n") && (last);
#R3 		($vec_num %1000 == 0) && (print "Vector Number: $vec_num\n");
#R3 		# find vcf name and increment usage count
#R3 		($buffer =~ /^\s*(\w+)/) && ($current_vcf = $1) || ($current_vcf = '0');# extract the vcf identifier
#R3 		## $current_vcf = ($1 eq '') ? '0' : $1;	# default to vcf 0 if none specified
#R3 		$vcfs{$current_vcf}++;
#R3 		&do_vector($current_vec, $current_vcf);
#R3 		($buffer =~ /(JMP|JSR|LDAL)\s+(\w+)/i) && (substr($label_ref{$pat_name},0,0) = "$2,");
#R3 	}
#R3 }
#R3 foreach $key (sort keys(%pat_aliases)) { print $key, ' = ',  $pat_aliases{$key}, "\n"; }
#R3 $aliases{$super_pat_name} = join (';', (sort keys(%pat_aliases)));
#R3 #d print "aliases:$super_pat_name\n", $aliases{$super_pat_name}, "\n";
#R3 } # end sub do_pattern

sub do_pattern {
local ($pat_name, $group, $pat_type) = @_;
local (
	$first_vector_header_num,
	$references,
	$micro,
	$vector,
	$load_var,
	@labels,
	$vec_num,
    $vcfs,
    $pat_aliases,
    %pat_aliases
);
    $buffer = '';
    $load_var = $pat_type . "_";
    print NEW_FILE "enVisionObject:\"bl8:R4.0\";\n";
    print NEW_FILE "Pattern $pat_name.$load_var {\n";
    print NEW_FILE "Type $pat_type;\n";
    while (!($buffer =~ /end;/i)) {
	    $buffer .= &get_line;

	# Remove (*comments*) - Note: delimiters changed from (* to {, and *) to }
	if ($buffer =~ /\(\*/) {
		$buffer =~ s/\(\*/{/g;
		$buffer =~ s/\*\)/}/g;
		while ($buffer =~ s/\{[^\{]*\}//) {}
		while ($buffer =~ /\{/) {
			$buffer .= &get_line;
			$buffer =~ s/\(\*/{/g;
			$buffer =~ s/\*\)/}/g;
			while ($buffer =~ s/\{[^\{]*\}//) {}
		}
	}

	# Process comments
	while ($buffer =~ /{/) {
		if ($buffer =~ s/{([^}]*)}//) { push(@comments, $1); }
		else { $buffer .= &get_line; }
	}

	# Process labels
	while ($buffer =~ s/^[^\*]*(\b\w+)[:#]+//) {
		push (@labels, $1);
	}

	# Process vector
	if ($buffer =~ s/(\*[^\*]*\*)//) {
		$vector = $1;
		$buffer =~ s/[\s\n]+/ /g;
		($buffer =~ s/,(.*)$//) && do {
            $micro = $1; 
            $micro =~ s/^\s+//g;
            $micro =~ s/\s+$//g;
            $micro =~ /(JSR|CJSR|JMP|CJMP|INTL|MJSR|LDAU|LDAL|LAA)\s+(.+)/i && do {
                $micro_instruction = "\U$1";
                $label_loc = $2;
                $label_loc =~ s/(^\d+)/_$1/;
                $micro = "$micro_instruction $label_loc";
            } || $micro =~ s/(.+)/\U$1/;
        };
		$references = $buffer; 
        $references =~ s/\s+//g;                            # remove spaces
        ($references eq '') && ($references = '0');         # if no TimeSet, set to default
        while ($references =~ s/\s*\b(\d+).*/_$1/) {}       # change numbered references into '_#'

        $buffer = '';

		### if (++$vec_num == 1) {
		&do_header ($vector, $header);
		if (++$vec_num == 1) {
            &do_header ($vector, $header);
			print NEW_FILE "Default SignalHeader SH$SigHeadNum;\n";
			$signal_header{$group} = "SH$SigHeadNum";
			$first_vector_header_num = $SigHeadNum;
		}
		if ($SigHeadNum != $first_vector_header_num) {
			$references .= " SH$SigHeadNum";
		}

		# Vector complete, now generate code
		if (scalar(@labels)) {
			while (scalar(@labels)) { print NEW_FILE '$', shift(@labels); }
			print NEW_FILE "\n";
		}
		print NEW_FILE "$vector $references\;";
		($micro ne '') && (print NEW_FILE "\t< $micro >") && ($micro = '');
        print NEW_FILE "\n";
        while (scalar(@comments)) { print NEW_FILE "\"", shift(@comments), "\"\n"; }

		&do_vector($vector, $references);
	}
}
print NEW_FILE "}\n";

    $ExternalRef .= "ExternalRef {\^\tType  = Pattern;\^";
    $ExternalRef .= "\tFile  = \"$evo_file_name\";\^";
    $ExternalRef .= "\tCache = $pat_name\.$load_var;\^";
    $ExternalRef .= "\tObjectInfo = \"$group\";\^}\^\\";
    #d print "ExternalRef : $ExternalRef\n";

#ExternalRef {
#	Type  = Pattern;
#	File  = "TDL0.evo";
#	Path  = "./";
#	CachePath  = "./";
#	Cache = TDL0.Dpm_;
#	ObjectInfo = "TDL_patterns";
#}
#ExternalRef { Type=Pattern; File="Z8600.evo"; Cache=Z8600.Dpm_; ObjectInfo=""; }     Tony's version

    #d foreach $key (sort keys(%pat_aliases)) { print $key, ' = ',  $pat_aliases{$key}, "\n"; }
#    $aliases{$pattern_group} = join (';', (sort keys(%pat_aliases)));
    $aliases{$pat_name} = join (';', (sort keys(%pat_aliases)));
}   # end do_pattern

# --------------------------------- do_vector ---------------------------------
sub do_vector {
local ($vector, $vcf) = @_;
local ($index, $id, @vector_aliases, $hex_signal_count, $hex_index, $hex_field_size, @hex_aliases);
$vector =~ s/[\s\*]*//g;	# remove all spaces and leading/trailing '*'
#d print "vec '$vector'\n";
@vector_aliases = split ('', $vector);
for ($index=0; $index<scalar(@vector_aliases); $index++) {
	$alias = $alias_pair{$vector_aliases[$index]};
	if ($alias =~ /(.)\*(\d+)/) {	# expand hex field within a vector
		$alias = "\L$1"; $hex_signal_count = $2;
		@hex_aliases = ();
		for ($hex_index=1; $hex_index<=$hex_signal_count; $hex_index++) { push (@hex_aliases, $alias); }
		$hex_field_size = int(($hex_signal_count+3)/4) +1;
		splice (@vector_aliases, $index, $hex_field_size, @hex_aliases);
		$alias = $alias_pair{$vector_aliases[$index]};
	}
	$pat_aliases{$vcf,$signal_list[$index],$alias}++;
	#d print "$index\t'$id'\n";
}
} # end of do_vector

# --------------------------------- do_header ---------------------------------
# This routine is called when the first vector is encountered or when a new
# header format is encountered. The function is to correlate the Pascal/TVC
# signal header list, the format list, and the vector. The result is a 
# SignalHeader object being generated.

sub do_header {
local ($vector, $header) = @_;
local (
	@format_recs,       # 'z/Z=dron,rz,NORM,EDGES,NORM,NORM,PAT'
	@signals,           # 'Pin0' '%Pin2' '%Pin10,7'
	@states,            # 'Z' '3' '3' '.' 
	$rec,               # single copy of format_recs
	$alias,             # 'L/H' 'Z*7'
	$attrs,             # 'dron,sbc,NORM,EDGES,NORM,NORM,PAT'
	$bus_format,        # $bus_format{'G'}='7' - number signals in a bus
	$xstate,            # index used for @states
	$xsignal,           # index used for @signals
	$num_signals        # number of signals in a bus
);

#d print "\nHeader: $header\n\nFormats: $formats\n\nVector: $vector\n\n";

$header =~ s/header//i;                     # remove the word 'HEADER'
$header =~ s/\s//g;                         # remove all spaces
$header =~ s/;//;                           # remove the trailing semicolon
$header =~ s/(\w+)/\U$1/g;                  # map to upper case
@signals = split (/,/, $header);

# Process the FORMAT records into the $format{} and $bus_format{} arrays
$formats =~ s/format//ig;
$formats =~ s/\s*//g;
@format_recs = split (/;/, $formats);
foreach $rec (@format_recs) {
	($alias, $attrs) = split (/=/, $rec);
	$format{$alias} = $attrs;
	($alias =~ /(\w+)\*(\d+)/) && ($bus_format{$1} = $2);
}

# Process the vector into the @states array
$vector =~ s/[\*\s]*//g;	# remove spaces and stars (*)
@states = split (//, $vector);
for ($xstate=0, $xsignal=0;;) {
	if ($num_signals = $bus_format{$states[$xstate]}) {
		#d print "Bus found\n";
		$signals[$xsignal] .= ",$num_signals";
		$xsignal += $num_signals;
		$xstate += int (($num_signals+7)/4);
	}
	else { ++$xstate; ++$xsignal; }
	#d print "xstate: $xstate, xsignal: $xsignal, signal: $signals[$xsignal]\n";
	($xstate >= $#states) && last;
}

# Create the $SignalHeader record
# $SignalHeader .= "SignalHeader SH$SigHeadNum {\n";
# $PatternGroup .= "\t" . "SignalHeader SH$SigHeadNum;{\n";
$SignalHeader = "{\n";
$SignalHeader .= "\tRate 1;\n\tDefault Format Fixed 1;\n";
$SignalHeader .= "\tSignals {";
for ($xsignal=0;;) {
	local ($group_name);
	$signal = $signals[$xsignal++];
	($signal =~ s/%//) && ($SignalHeader .= "\n\t\t%");
	if ($signal =~ s/,(\d+)//) {
		$num_signals = $1;
		$SignalHeader .= "SB` { Bus $signal ";
		for ($num_signals--; $num_signals>0; $xsignal++,$num_signals--) {
			$signal = $signals[$xsignal];
			$signal =~ s/%//;
			$SignalHeader .= "$signal ";
		}
		$SignalHeader .= "; Radix Hex; } ";

		# See if the list of signals already has a group name assigned
		$SignalHeader =~ /SB` { Bus (.*) ;/;
		$list_of_signal_names = $1;
		$list_of_signal_names =~ s/ /,/;
		foreach $pg (keys (%pin_groups)) {
			($pin_groups{$pg} eq $list_of_signal_names) && ($group_name = $pg, last);
		}
		if ($group_name) { $SignalHeader =~ s/SB`/$group_name/; }

		# Group does not exist, create a new one
		else {
			$SigBusNum++;
			$SignalHeader =~ s/SB`/SB$SigBusNum/;
			$pin_groups{"SB$SigBusNum"} = $list_of_signal_names;
		}
	}
	else {
		$SignalHeader .= "$signal ";
	}
	($xsignal > $#signals) && last;
}
$SignalHeader .= "\n\t}\n";	# end of Signals
$SignalHeader .= "}\n";		# end of SignalHeader
$SigHeadNum = -1;

# Search for the newly created header in the list of headers
for ($xheader=0; $xheader<=$#SignalHeaders; $xheader++) {
	if ($SignalHeader eq $SignalHeaders[$xheader]) {
		$SigHeadNum = $xheader;
		last;
	}
}

# add a new SignalHeader to the list
if ($SigHeadNum == -1) {
	push (@SignalHeaders, $SignalHeader);
	$SigHeadNum = $#SignalHeaders;
	#d print "SignalHeader SH$SigHeadNum $SignalHeader";
}
} # end of do_header

# -------------------------------------------------------------------------
sub do_timing_pattern {
local ($vcfs, $vec_num);
$timing_pattern_block = '';
&get_line;
while ($line_buf !~ /\bEND\s*;/i) {
	#d ($index++ < 20) && (print $line_buf);
	$timing_pattern_block .= $line_buf;
	&get_line;
}
$timing_pattern_block =~ s/\(\*/{/g;
$timing_pattern_block =~ s/\*\)/}/g;
$timing_pattern_block =~ s/{[^}]*}//g;      # remove comments
$timing_pattern_block =~ s/ *//g;	        # remove all spaces
$timing_pattern_block =~ s/\n*//g;	        # remove all end line characters

## The following code has moved to statements.pl
## @timing_pattern_recs = split (/;/, $timing_pattern_block);
## foreach $timing_pattern_rec (@timing_pattern_recs) {
## 	print "$timing_pattern_rec\n";
## 	($timing_pattern_rec =~ s/^(\w+)://) || die "No label on a Timing Pattern Vector\n";
## 	$tss_name = $1;
## 	($timing_pattern_rec =~ s/(IN|IN_OUT|)\s*\[([^\]]*)\]//i) && (@tssm_list_IN = split (//, $2));
## 	($timing_pattern_rec =~ s/(OUT|IN_OUT|)\s*\[([^\]]*)\]//i) && (@tssm_list_OUT = split (//, $2));
## 	($timing_pattern_rec =~ s/PERIOD\s*\[(.)\]//i) && ($tssm_PERIOD = $1);
## 	for ($index=0; $index<=$#tssm_list_IN; $index++) {
## 		$signal = $signal_list[$index];
## 		$alias = $tssm_list_IN[$index];
## 		$gts_name = $timing_symbols{$alias};
## 		($dt1, $dt2, $dt3, $dt4) = split (/,/, $markers{$gts_name.$signal});
## 		$alias = $tssm_list_OUT[$index];
## 		$gts_name = $timing_symbols{$alias};
## 		($xx1, $xx2, $xx3, $xx4, $ct1, $ct2) = split (/,/, $markers{$gts_name.$signal});
## 		$markers{$tss_name.$signal} = join (',', $dt1, $dt2, $dt3, $dt4, $ct1, $ct2);
## 	}
## }
} # end of sub do_timing_pattern

# -------------------------------------------------------------------------
sub write_pso_file {
local ($file_name) = @_;
local ($pats_written);
open (PSO, ">$file_name") || die "Couldn't open file $pso_file for output\n";
foreach $pat_name (sort keys %pat_list) {
	print PSO "pat_name:$pat_name:", $pat_list{$pat_name}, "\n";
}
foreach $pat_name (sort keys %pat_info) {
    print PSO "pat_info:$pat_name:", $pat_info{$pat_name}, "\n";
}

#print PSO "formats:pattern_group $pat_path\t";
#foreach $key (sort keys (%format)) { print PSO "$key ", $format{$key}, "\t"; }
#print PSO "\n";

#   Write out formats (Format data) for each pattern
foreach $pat_name (sort keys %pat_list) {
    print PSO "formats:$pat_name=", $format_info{$pat_name}, "\n";;
}

foreach $pat_name (sort keys %pat_list) {
	$pattern_group = $pat_list{$pat_name};
#	($pats_written{$pattern_group} eq 'done') && next;
#	print PSO "aliases:$pattern_group=", $aliases{$pattern_group}, "\n";
	print PSO "aliases:$pattern_group=", $aliases{$pat_name}, "\n";
#	print PSO "aliases:$pat_name=", $aliases{$pat_name}, "\n";
#	$pats_written{$pattern_group} = 'done';
}

#   Write out pat_sig_order (PinName order from Header) for each pattern
foreach $pat_name (sort keys %pat_list) {
	$pattern_group = $pat_list{$pat_name};
    print PSO "sig_order:$pattern_group=", $pat_sig_order{$pattern_group}, "\n";
}

print PSO "timing_symbols:$timing_symbol_block\n";
print PSO "timing_pattern:$timing_pattern_block\n";

local ($SignalHeader);
for ($sh_num=0; $sh_num<=$#SignalHeaders; $sh_num++) {
	$SignalHeader .= "SignalHeader SH$sh_num $SignalHeaders[$sh_num]";
}
$SignalHeader =~ s/\n/\\/g;
print PSO "signal_headers:$SignalHeader\n";

#   Write out ExternalRefs
print PSO "external_refs:$ExternalRef\n";

close PSO;
}   # end sub write_pso_file

# -------------------------------------------------------------------------
sub read_pso_file {
local ($file_name) = @_;
local ($format_rec, @temp_format_array, $evo_file, $pattern_name);
$/ = "\n";	# set input record separator to 'new line'
open (PSO, "$file_name") || die "Couldn't open file $pso_file for input\n";
while (<PSO>) {
	REC_TYPE: {
		/^pat_name:(\w*):(\w*)/ && do {
			$pat_list{$1} = $2;
			last REC_TYPE;
		};
#		s/^formats:(\w+) ([^\t]*)\t// && do {
#			$pattern_group = $1; $pat_path = $2;
#			@temp_format_array = split (/\t/, $_);
#			foreach $format_rec (@temp_format_array) { $format_rec =~ /(.+) (.*)/ && ($format{$1} = $2); }
#			print "\nFormats (from pso file):\n";
#			foreach $key (keys (%format)) { print "\t$key\t", $format{$key}, "\n"; }
#			last REC_TYPE;
#		};
		s/^formats:// && s/\n// && do {
            s/(\w+)=// && ($format_info{$1} = $_);
			last REC_TYPE;
		};
		/^aliases:/ && do {
			/^aliases:(\w+)=(.*)/ && do {
				$aliases{$1} = $2;
				## $pat_list{$1} = $pattern_group;
            };
			#d print "aliases:$1 (from pso file)\n", $aliases{$1}, "\n";
			last REC_TYPE;
		};
		s/^timing_symbols:// && s/\n// && do {
			@timing_symbol_recs = split (/;/, $_);
		 	foreach $timing_symbol_rec (@timing_symbol_recs) {
		 		#d print "$timing_symbol_rec\n";
		 		($timing_symbol_rec =~ /(.)=(\d*)/) || (die "Timing Symbol syntax error\n");
                $lts = $1;
		 		$timing_symbols{$lts} = $2;
				$timing_symbols{$lts} =~ s/^0+\B//;         # remove leading 0's
                $timing_symbols{$lts} =~ s/(\d+)/_$1/;      # precede LTS with '_'
	 		}
			last REC_TYPE;
		};
		s/^timing_pattern:// && s/;\n// && do {
			$timing_pattern_block = $_;
			last REC_TYPE;
		};
		s/^sig_order:// && s/\n// && do {
			s/(\w+)=// && ($pat_sig_order{$1} = $_);
			last REC_TYPE;
		};
		s/^signal_headers:// && do {
			s/\n//g;
			s/\\/\n/g;
			$SignalHeader = $_;
			last REC_TYPE;
		};
        /^pat_info:(\w*):(\w*):(\w*)/ && do {
            $pattern_group_rec{$2} = $3;
            last REC_TYPE;
        };
        s/^external_refs:// && do {
            s/\n//g;                                    # remove \n
            @external_refs_recs = split (/\\/, $_);
            foreach $external_refs_rec (@external_refs_recs) {
                #d print "$external_refs_rec\n";
                $external_refs_rec =~ /\"([^\.]+)/ && ($evo_file = $1);
                $external_refs_rec =~ /Cache = ([^\.]+)/ && ($pattern_name = $1);
                $external_refs{$evo_file.$pattern_name} = $external_refs_rec;
            }
            last REC_TYPE;
        };
	}
}
close PSO;
}   # end sub read_pso_file

# --------------------------------- get_line ---------------------------------
sub get_line {
local ($path, $include);
if ($in_include) {
    $line_buf = <INCLUDE_FILE>;
    (eof (INCLUDE_FILE)) && (close (INCLUDE_FILE)) && ($in_include = 0);
}
else {
    $line_buf = <PAT_FILE>;
    if ($line_buf =~ /^\s*%include\s*'([^']+)'/i) {
        $include = $1;
        ($file_name =~ /(.*\/)/ ) && ($path = $1) || ($path = '');
        while ($file_name =~ s/\$(\w+)/$ENV{$1}/) {}     # evaluate environment variables ($)
        open (INCLUDE_FILE, "$path$include") || die "couldn't open source file: $1 \n";
        $line_buf = <INCLUDE_FILE>;
        $in_include++;
    }
}
$line_buf;
}   # end of get_line

# -------------------------------------------------------------------------
# R3 version of get_line
# sub get_line {
# if ($in_include) {
# 	$line_buf = <INCLUDE_FILE>;
# 	(eof (INCLUDE_FILE)) && (close (INCLUDE_FILE)) && ($in_include = 0);
# }
# else {	$line_buf = <PAT_FILE>;
# 	if ($line_buf =~ /^\s*%include\s*'([^']+)'/i) {
# 		open (INCLUDE_FILE, $1) || die "couldn't open source file: $1 \n";
# 		$line_buf = <INCLUDE_FILE>;
# 		$in_include = 1;
# 	}
# }
# } # end of get_line
# -------------------------------------------------------------------------
$result = 1;    # Return flag for require()

