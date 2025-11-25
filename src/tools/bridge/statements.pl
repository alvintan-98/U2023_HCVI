# *SCCS = "@(#) 8/5/94 8.11 statements.pl LTX"
#  --------------------------------- History ---------------------------------
# File name: statements.pl
# Main program module: PascalBridge
# Purpose: Process tester statements from a .TEST file
# History:
#   02/01/93 -tt- Original program
#	03/03/93 -tt- Added the creation of the 'fmt' files for user to define the formats
#	04/06/93 -tt- Changed to using the xlate info from enVision to form .eva waveform syntax
#	05/24/93 -tt- Many changes during checkout for Rev 1.
#	10/26/93 -tt- Changes fixed in handling of timing patterns with the sh test program
#   10/30/93 -tt- Changed to derive super pattern name from com_wcm field
#	11/09/93 -tt- Fixed problem with Timing Pattern output timing using input time sets.
#	11/17/93 -tt- Fixed so that low speed error mask in Pascal masks errors in enVision
#	12/14/93 -tt- Changed 'Mask' to 'Error_Mask', and added defaults for PIN_MODE statement.
#	03/03/94 -wmk- Retain Parameter_Edit nomenclature in markers and timing statements.
#	06/06/94 -tt- Modified to create WaveformTable syntax for R4.0.
#	06/07/94 -tt- Added the SignalHeaders to the .eva file
#   06/15/94 -wmk- Added Data/Enable to WFT Drive and Data/Enable/Control to WFT Compare.
#   08/05/94 -wmk- Resolved case sensitivities of waveform references in patterns
#                  to timing_pattern labels.
#
# --------------------------------- Copyright ---------------------------------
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

# --------------------------------- extract_test_statements ---------------------------------
sub extract_test_statements {
	local ($test_name) = @_;
	local ($index, @stmts, $stmt_num, $pin_list);

	# Read in the Pascal (.test) file
	print "Extracting test statements from file: $test_name\n";
	open (PASCAL_SOURCE, $test_name) || die "couldn't open source file: $test_name \n";
	$/ = '__!!__';
	$_ = <PASCAL_SOURCE>;
	$; = "\t";      # separator for multi-dimensional arrays

	# Clean up the file and split into the @stmts array
	while (s,^//[^\n]*\n,,g) {}	# remove all lines beginning with //
	s/\(\*/{/g; s/\*\)/}/g;		# change (*comments*) into {comments}
	while (s/{[^{}]*}//g) {}        # remove all comments (Note: consider nested comments)
	s/\n/ /g;       # remove all new lines
	s/\s+/ /g;      # reduce multiple spaces to a single space
	s/(BEGIN|;|THEN|ELSE|REPEAT)/$1\n/ig;
	@stmts = split (/\n/);

	# Remove all statements that are not processable tester statements
	for ($index=$#stmts; $index>=0; $index--) {
	        $stmts[$index] =~ s/^\s*//;      # remove leading spaces
	        if (! ($stmts[$index] =~ /^(procedure|function|pin_mode|timing|markers|test_pattern|sbc_clock)\b/i)) {
	                splice (@stmts, $index, 1);
		}     
	} 

	foreach $stmt (@stmts) {
		$stmt =~ s/^PROCEDURE/\nPROCEDURE/i;
		$stmt =~ s/^FUNCTION/\nFUNCTION/i;
	        #d print ++$stmt_num, ': ', $stmt, "\n";
	        print TSO "$stmt\n";
	}
	close (PASCAL_SOURCE);

}	# end extract_test_statements

# --------------------------------- do_test_statements ---------------------------------
sub do_test_statements {
local ($test_name) = @_;
local ($index, @stmts, $stmt_num, $pin_list, $drv_tbl, $drv_attrs, $cmp_tbl, $cmp_attrs,
$pin_mode_p0, $pin_mode_p1, $pin_mode_p2, $format_p0, $format_p1, $format_p1a, $format_p2, $format_p3, $format_p4, $format_p5,
$path);

# initialize constant arrays for translating the attributes from the PIN_MODE and FORMAT statements
%pin_mode_p0 = (
	'ANRZ',		'Anrz',
	'ARZ',		'Arz',
	'DROFF',	'Droff',
	'FRZ',		'Frz');
%pin_mode_p1 = (
	'FLOAT',	'Float',
	'LEVEL',	'Level',
	'MASK',		'Error_Mask',		# 'Error_Mask' is controlled by the Test Method
	'NORM',		'Norm',             # !! same as Active ??
	'STATE',	'State');           # !! there is no State
%pin_mode_p2 = (
	'DRIVE_HI',	'Dhigh',
	'DRIVE_LOW','Dlow',
	'NORM',		'Lnorm',
	'OFF',		'Loff',
	'ON',		'Lon',
	'PULL_DOWN','Pull_down',
	'PULL_UP',	'Pull_up');
%format_p0 = (
    'DRON',     'Don',
	'DROFF',	'Doff',
	'',         'Don');
%format_p1 = (
	'RZ',       'Rz',		'RZI',      'Rz',
	'RO',       'Ro',		'ROI',      'Ro',
	'NRZ',      'Nrz',		'NRZI',  	'Nrz',
	'SBC',      'Sbc',		'SBCI',	    'Sbc',
	'',	'Rz');
%format_p1a = (
	'RZ',       'Dtrue',	'RZI',      'Dinv',
	'RO',       'Dtrue',	'ROI',      'Dinv',
	'NRZ',      'Dtrue',	'NRZI',     'Dinv',
	'SBC',      'Dtrue',	'SBCI',     'Dinv',
	'',	'Dtrue');
%format_p2 = (
	'NORM',     'Dnorm',
	'DT1',      'Dt1',
	'DT2',      'Dt2',
	'BOTH',     'Dboth',
	'',         'Dnorm');
%format_p3 = (
	'EDGES',            'Edge',
	'ACTIVE_WINDOW',	'Active window',
	'FLOAT_WINDOW',		'Float window',
	'ACTIVE_EDGE',		'Active edge',
	'',                 'Edge');
%format_p4 = (
	'NORM',     'Cnorm',
	'CT1',      'Ct1',
	'CT2',      'Ct2',
	'BOTH',     'Cboth',
	'',         'Cnorm');
%format_p5 = (
	'NORM',     'Ctrue',
	'INV',      'Cinv',
	'',         'Ctrue');

# Read in the enVision waveform translation tables (use only the first Events record)
$path = $0; $path =~ s,(/)?[^/]*$,$1,;	# find the path where ev_bridge.pl was executed
open (DRV_TRANS, join ('', $path, 'DrvTransTable.compress')) || die "couldn't open DrvTransTable\n";
while (<DRV_TRANS>) {
	if (/Events: (.*)$/ && $drv_attrs ne '') { $drv_tbl{$drv_attrs} = $1; }
	if (/^Attrs: (.*)$/ && $drv_tbl{$1} eq '') { $drv_attrs = $1;}
	else {$drv_attrs = '';}
}
close DRV_TRANS;

open (CMP_TRANS, join ('', $path, 'CmpTransTable.compress')) || die "couldn't open CmpTransTable\n";
while (<CMP_TRANS>) {
	if (/Events: (.*)$/ && $cmp_attrs ne '') { $cmp_tbl{$cmp_attrs} = $1; }
	if (/^Attrs: (.*)$/ && $cmp_tbl{$1} eq '') { $cmp_attrs = $1;}
	else {$cmp_attrs = '';}
}
close CMP_TRANS;

# Read in the Pascal (.test) file
#d print "\nTest Statements in File: $test_name\n";
open (PASCAL_SOURCE, $test_name) || die "couldn't open source file: $test_name \n";
$/ = '__!!__';
$_ = <PASCAL_SOURCE>;
$; = "\t";	# separator for multi-dimensional arrays

# Clean up the file and split into the @stmts array
while (s/{[^{}]*}//g) {}	# remove all comments (Note: consider nested comments)
s/\n/ /g;	# remove all new lines
s/\s+/ /g;	# reduce multiple spaces to a single space
s/(BEGIN|;|THEN|ELSE|REPEAT)/$1\n/ig;
@stmts = split (/\n/);

# Remove all statements that are not processable tester statements
for ($index=$#stmts; $index>=0; $index--) {
	$stmts[$index] =~ s/^\s*//;      # remove leading spaces
	if (! ($stmts[$index] =~ /^(PIN_MODE|TIMING|MARKERS|TEST_PATTERN|SBC_CLOCK|PROCEDURE)\b/i)) {
		splice (@stmts, $index, 1);
	}
}

foreach $stmt (@stmts) {
	#d print ++$stmt_num, ': ', $stmt, "\n";
	PROC_STMT: {
		$stmt =~ /^TIMING/i && (&do_timing, last PROC_STMT);
		$stmt =~ /^MARKERS/i && (&do_markers, last PROC_STMT);
		$stmt =~ /^SBC_CLOCK/i && (&do_sbc_clock, last PROC_STMT);
		$stmt =~ /^SYNC_CLOCK/i && (&do_sync_clock, last PROC_STMT);
		$stmt =~ /^PIN_MODE/i && (&do_pin_mode, last PROC_STMT);
		$stmt =~ /^TEST_PATTERN/i && (&do_test_pattern, last PROC_STMT);
		$stmt =~ /^PROCEDURE/i && (&do_procedure, last PROC_STMT);
	}
}
}	# end of do_test_statements

# -------------------------------------------------------------------------
sub do_timing {
	local ($per_expr);
	#d print ++$stmt_num, ': ', $stmt, "\n";
	$stmt =~ /timing\s*(\w+)\b/i;			# locate the global time set (vcf) name
	$latest_vcf = $1;
	$latest_vcf =~ s/^0+\B//;			# remove all leading 0's
	$latest_vcf =~ s/^(\d)/_$1/;			# add underscore to numerical references
	if ($stmt =~ /:(\w+)\s+of/i) {			# locate optional params :dual :single :efm
		$timing{$latest_vcf, 'opt'} = $1;
	}
	else { $timing{$latest_vcf, 'opt'} = ''; }
	### $stmt =~ s/(_nom|_min|_max)\b//g;		# remove the subscripts from parameter edit
	$stmt =~ s/_nom/.Typ/ig;               # && $stmt =~ s/(\w+)(.Typ)/$param_look_up{$1}$2/g;
	$stmt =~ s/_min/.Min/ig;               # && $stmt =~ s/(\w+)(.Min)/$param_look_up{$1}$2/g;
	$stmt =~ s/_max/.Max/ig;               # && $stmt =~ s/(\w+)(.Max)/$param_look_up{$1}$2/g;
	if ($stmt =~ /of\s+period\s*\(\s*([\w\.]+)[\s\),]/i) {	# locate the period expression
		$per_expr = $1;
		$per_expr =~ s/(\d+)([munp]?)s/$1\l$2\uS/ig;        # map x.xxxns to x.xxxnS
		$timing{$latest_vcf, 'per'} = $per_expr;
	}
	else { $timing{$latest_vcf, 'per'} = 'undef_time'; }	# undef_time is an error default value
}

# -------------------------------------------------------------------------
sub do_markers {
	local (@pin_array, $dt1_last, $dt2_last, $dt3_last, $dt4_last, $ct1_last, $ct2_last);
	#d print ++$stmt_num, ': ', $stmt, "\n";
	$stmt =~ s/\s*//g;
	$stmt =~ s/markers\(//i;
	$stmt =~ s/\);$//;     # remove trailing parens and semicolon
	### $stmt =~ s/(_nom|_min|_max)\b//g;
	$stmt =~ s/_nom/.Typ/ig;               # && $stmt =~ s/(\w+)(.Typ)/$param_look_up{$1}$2/g;
	$stmt =~ s/_min/.Min/ig;               # && $stmt =~ s/(\w+)(.Min)/$param_look_up{$1}$2/g;
	$stmt =~ s/_max/.Max/ig;               # && $stmt =~ s/(\w+)(.Max)/$param_look_up{$1}$2/g;
	do {} while ($stmt =~ s/(\[[^\]]*),/$1:/);      # change pin name separator from , to :
	($pin_expr, $dt1, $dt2, $dt3, $dt4, $ct1, $ct2) = split (/,/, $stmt);
	$pin_expr =~ s/:/,/g;                   # change the pin name separators back to ,
	$pin_group_data = '_temp_goup_ ='.$pin_expr;
	&do_pin_group;
	@pin_array = split (/\+/, $pg_array{'_temp_goup_'});
	foreach $pin (@pin_array) {
		($dt1_last, $dt2_last, $dt3_last, $dt4_last, $ct1_last, $ct2_last) = split (/,/, $markers{$latest_vcf, $pin});
		($dt1 eq '-') && ($dt1 = $dt1_last);
		($dt2 eq '-') && ($dt2 = $dt2_last);
		($dt3 eq '-') && ($dt3 = $dt3_last);
		($dt4 eq '-') && ($dt4 = $dt4_last);
		($ct1 eq '-') && ($ct1 = $ct1_last);
		($ct2 eq '-') && ($ct2 = $ct2_last);
		$markers{$latest_vcf, $pin} = join (',', $dt1, $dt2, $dt3, $dt4, $ct1, $ct2);
		
	}
} # end do_markers

# -------------------------------------------------------------------------
sub do_sbc_clock {
	#d print ++$stmt_num, ': ', $stmt, "\n";
	print "WARNING: SBC_CLOCK not implemented.\n";
} # end do_sbc_clock

# -------------------------------------------------------------------------
sub do_sync_clock {
	#d print ++$stmt_num, ': ', $stmt, "\n";
	print "WARNING: SYNC_CLOCK not implemented.\n";
} # end do_sync_clock

# -------------------------------------------------------------------------
sub do_pin_mode {
	local (@pin_array);
	#d print ++$stmt_num, ': ', $stmt, "\n";
	$stmt =~ s/^pin_mode\s*\(//i;                           # remove the leading 'pin_mode statement id'
	$stmt =~ s/\s*\)\s*;\s*$//;                             # remove trailing parens and semicolon
	$stmt =~ s/\s*//g;                                      # remove white space
	do {} while ($stmt =~ s/(\[[^\]]*),/$1:/);              # change pin name separator from , to :
	($pin_expr, $opts1, $opts2, $opts3, $opts4) = split (/,/, $stmt);
	($opts1 eq '') && ($opts1 = 'DROFF');
	($opts2 eq '') && ($opts2 = 'MASK');
	($opts3 eq '') && ($opts3 = 'OFF');
	($opts4 eq '') && ($opts4 = 'GLOBAL');
	## ($stmt =~ s/(\[[^\]]*)\]\s*,//) || ($stmt =~ s/^([^,]*),//) && ($pin_expr = $1);
	## ($opts1, $opts2, $opts3, $opts4) = split (/,/, $stmt);
	$pin_expr =~ s/:/,/g;			# change the pin name separators back to ,
	$pin_group_data = '_temp_goup_ ='.$pin_expr;
	&do_pin_group;
	## &expand_pin_expr ($pin_expr);		# build the $pin_list for this expression
	@pin_array = split (/\+/, $pg_array{'_temp_goup_'});
	foreach $pin (@pin_array) {
 		$pin_mode{$pin} = join (',', $pin_mode_p0{"\U$opts1"}, $pin_mode_p1{"\U$opts2"}, $pin_mode_p2{"\U$opts3"});
		#d print "Pin Mode\t$pin\t$pin_mode{$pin}\n";
	}
}
# -------------------------------------------------------------------------
sub do_procedure {
	#d print ++$stmt_num, ': ', $stmt, "\n";
	$stmt =~ /^PROCEDURE\s+(\w*)\b/i && ($proc_name = $1);
}

# -------------------------------------------------------------------------
# expand_pin_expr - Process the input argument as a Pascal pin expression
# and return the results in the global array named $pin_list. For each
# $pin_name in the group, $pin_list{$pin_name} will be positive.
#
# Typical Pascal pin expression: QS + Stats + BHE_stats + [Lock,RD]
# 5/18/93 - This subroutine has been replaced with calls to the pin_group
#	processing routine in ev_bridge.pl.
# -------------------------------------------------------------------------
# sub expand_pin_expr {
# 	local ($pin_expr) = @_;
# 	local ($subtract, @sub_pin_list);
# 	%pin_list = ();
# 	$pin_expr =~ s/\s//g;
# 	while (length ($pin_expr)) {
# 		# Process the sign, if any
# 		if ($pin_expr =~ s/^([+-])+\s*//) {
# 			$subtract = ($1=='-');
# 		}
# 		else { $subtract = 0; }
# 		# Process a pin set
# 		if ($pin_expr =~ s/^\[([^\]]*)\]//) {
# 			$pins = $1;
# 			$pins =~ s/(.*)/\U$1/;
# 			@sub_pin_list = split (/:/, $pins);
# 			foreach $pin (@sub_pin_list) {
# 				if ($subtract) { $pin_list{$pin} = 0; }
# 				else { $pin_list{$pin}++; }
# 			}
# 		}
# 		# Process a pin group name
# 		else {
# 			$pin_expr =~ s/^(\w+)\b//;
# 			$pg_name = "\L$1";
# 			@sub_pin_list = split (/\+/, $pg_array{$pg_name});
# 			foreach $pin (@sub_pin_list) {
# 				if ($subtract) { $pin_list{$pin} = 0; }
# 				else { $pin_list{$pin}++; }
# 			}
# 		}
# 
# 	}
# }
# 
# -------------------------------------------------------------------------
sub do_test_pattern {
	$; = "\t";      # separator for multi-dimensional arrays
	local (@cf_recs, @cf_recs2, @cf_recs3, $cf_rec, $attr_rec, $events, $values, @values, $row_num,
		$time_value, $state_name, $marker_num,
		$timing_pattern_recs, $timing_pattern_rec, $tss_name, @tssm_list_IN, @tssm_list_OUT, $tssm_PERIOD,
		$index, $signal, $alias, $gts_name, $dt1, $dt2, $dt3, $dt4, $ct1, $ct2, $xx1, $xx2, $xx3, $xx4
	);
# can delete row_num

	#d print ++$stmt_num, ': ', $stmt, "\n";

	#d print "Pin Mode:\n";
	#d foreach $key (keys (%pin_mode)) { print "\t", $key, ' ', $pin_mode{$key}, "\n"; }
	#d print "Timing:\n";
	#d foreach $key (keys (%timing)) { print "\t", $key, ' ', $timing{$key}, "\n"; }
	#d print "Markers:\n";
	#d foreach $key (keys (%markers)) { print "\t", $key, ' ', $markers{$key}, "\n"; }
	$stmt =~ /\(\s*(\w+)\b.*:\s*(\w+)\b/ && ($pat_file_name = "$1", $pat_name = "\U$2");
	($pattern_group, $path_name) = split (/:/, $pat_list{$pat_name});
	@signal_list = split (/,/, $pat_sig_order{$pattern_group});

	# If a timing pattern exists, then build the marker records for each timing vector
	@timing_pattern_recs = split (/;/, $timing_pattern_block);
	if ($#timing_pattern_recs > -1) { print "\nProcessing Timing Pattern\(s\)\n"; }
	foreach $timing_pattern_rec (@timing_pattern_recs) {
		#d print "$timing_pattern_rec\n";
		($timing_pattern_rec =~ s/^(\w+)://) || die "No label on a Timing Pattern Vector\n";
        $timing_pattern_label = $1;
		$tss_name = "\U$timing_pattern_label";
		($timing_pattern_rec =~ s/PERIOD\s*\[(.)\]//i) && ($tssm_PERIOD = $1);
		($timing_pattern_rec =~ s/(\bIN\b)\s*\[([^\]]*)\]//i) && (@tssm_list_IN = split (//, $2));
		($timing_pattern_rec =~ s/(\bOUT\b)\s*\[([^\]]*)\]//i) && (@tssm_list_OUT = split (//, $2));
		($timing_pattern_rec =~  /(IN_OUT|)\s*\[([^\]]*)\]/i) && (@tssm_list_IN = @tssm_list_OUT = split (//, $2));
		$gts_name = $timing_symbols{$tssm_PERIOD};
		$timing{$tss_name,'per'} = $timing{$gts_name,'per'};
		for ($index=0; $index<=$#tssm_list_IN; $index++) {
			$signal = $signal_list[$index];
			$alias = $tssm_list_IN[$index];
			$gts_name = $timing_symbols{$alias};
			($dt1, $dt2, $dt3, $dt4) = split (/,/, $markers{$gts_name,$signal});
			$alias = $tssm_list_OUT[$index];
			$gts_name = $timing_symbols{$alias};
			($xx1, $xx2, $xx3, $xx4, $ct1, $ct2) = split (/,/, $markers{$gts_name,$signal});
			$markers{$tss_name,$signal} = join (',', $dt1, $dt2, $dt3, $dt4, $ct1, $ct2);
            ($markers{$tss_name,$signal} =~ /,,,,,/) && (print "WARNING: No timing found for pin $signal on TSSM label $timing_pattern_label, LTS $gts_name\n");
		}
	}

	print "\nCreating WaveformTable, proc: $proc_name, PatternGroup: $pattern_group, Pattern: $pat_name\n";
	@pat_aliases = split (/;/, $aliases{$pattern_group});
#	@pat_aliases = split (/;/, $aliases{$pat_name});
	(@pat_aliases == ()) && print "ERROR: Pattern $pat_name has no aliases in the .pso file\n";
    foreach $alias_rec (@pat_aliases) {
		($wvfm_ref,$signal,$alias_pair) = split (/\t/, $alias_rec);
        $vcf = "\U$wvfm_ref";
		$attr = $pin_mode{$signal};
		($attr eq '') && ($attr = 'Anrz,Norm,DrvNonmuxed,Single')
		&& (print "WARNING: Pin_Mode undefined, using default for: $pat_name, $wvfm_ref, $signal\n");
		$marker = $markers{$vcf,$signal};
		push (@cf_recs, "$vcf;$attr;$marker;$alias_pair;$signal");
    }

	# combine all signals with like attributes into one record
	@cf_recs = sort (@cf_recs);
	$cf_rec = $cf_recs[0];
	$cf_rec =~ /^(.*);(.*)/ && ($attr_rec = $1);
	for ($index=1; $index<=$#cf_recs; $index++) {
		# if prior record contains same attrs, include this pin name to the pin expression
		if (($cf_recs[$index] =~ /^(.*);(.*)/) && ($1 eq $attr_rec)) {
			#d print "1: $1   2: $2   cf_rec: $cf_rec\n";
			$cf_rec = join ('+', $cf_rec, $2);
		}
		# new attrs, output this record to new list of cf_rec's
		else {
			$attr_rec = $1;
			push (@cf_recs2, $cf_rec);
			$cf_rec = $cf_recs[$index];
		}
	}
	push (@cf_recs2, $cf_rec);	# output the last record
	($cur_vcf,$attr,$values,$alias_pair,$signal) = split (/;/, $cf_recs2[0]);
	foreach $cf_rec (@cf_recs2) {
		($vcf,$attr,$values,$alias_pair,$signal) = split (/;/, $cf_rec);
		($vcf ne $cur_vcf) && (&create_wft ($cur_vcf)) && ($cur_vcf = $vcf) && (@cf_recs3 = ());
		push (@cf_recs3, $cf_rec);
	}
	&create_wft ($cur_vcf);
} # end of do_test_pattern

# --------------------------------- create_wft --------------------------------
sub create_wft {
	local ($vcf) = @_;
	local (@time_values, $vcf_to_print, $alias_0, $alias_1);

    # Process each of the WFT records and generate the .eva code
	$vcf_to_print = $proc_name.'_'.$vcf;
	$vcf_to_print =~ s/^(\d)/VCF_$1/;
	print "\tWaveformTable $vcf_to_print\n";
	($symbol_table{$vcf_to_print}++) && print "WARNING: Symbol '$vcf_to_print' is used multiple times\n";
#R3 print EVA "CycleFormat $vcf_to_print {\n";
#R3 print EVA "\tSuperPattern = $super_pat_name;\n";
#R3 print EVA "WaveformTable $vcf_to_print $super_pat_name {\n";
	print EVA "WaveformTable $vcf_to_print {\n";
	print EVA "\tPeriod \"$timing{$vcf,'per'}\";\n";
#	$row_num = 0;

    # For the given pattern, get the cooresponding Format info
    @temp_format_array = split (/\t/, $format_info{$pat_name});
    foreach $format_rec (@temp_format_array) { $format_rec =~ /(.+) (.*)/ && ($format{$1} = $2); }
    #d print "\nFormats (from pso file):\n";
    #d foreach $key (keys (%format)) { print "\t$key\t", $format{$key}, "\n"; }

	foreach $cf_rec (@cf_recs3) {
		($vcf,$attr,$values,$alias_pair,$signal) = split (/;/, $cf_rec);
		#d $cf_rec =~ s/;/\n/g; print "----------\n$cf_rec\n"; print $format{$alias_pair}, "\n";
		@pin_mode_attrs = split (/,/, $attr);
        $alias_pair =~ /([^\/]?)\/?(.?)/ && ($alias_0 = $1, $alias_1 = $2);
		$alias = $alias_pair;
		$alias =~ s!.?/(.)!$1!;		# reduce to only one alias character
		@format_attrs = split (/,/, $format{$alias});

#R3     print EVA "\tRow {\n";
#R3     print EVA "\t\tGroup = Expr { String = \"$signal\"; }\n";
#R3     print EVA "\t\tAliases = \"$alias_pair\";\n";
#R3     print EVA "\t\tPinCycleFormat[0] =         PinCycleFormat  {\n";

#		print EVA "\tCell \"$signal\" $alias_pair {\n";
        if ($alias_0 eq '') { print EVA "\tCell \"$signal\" $alias_1 {\n"; } elsif
           ($alias_1 eq '') { print EVA "\tCell \"$signal\" $alias_0 {\n"; } else
                            { print EVA "\tCell \"$signal\" $alias_pair {\n"; }

		# create WFT Drive events
		local ($ts_drive_formats);
		$xlate_attr_rec = 'Mcm';
		$xlate_attr_rec .= ', '.$format_p0{$format_attrs[0]};	# Don
		$xlate_attr_rec .= ', '.$format_p1a{$format_attrs[1]};	# Dtrue
		$xlate_attr_rec .= ', '.$format_p2{$format_attrs[2]};	# Dnorm
		$xlate_attr_rec .= ', '.$format_p1{$format_attrs[1]};	# Rz
		$xlate_attr_rec .= ', '.$pin_mode_attrs[0];             # Anrz
		$xlate_attr_rec .= ', '.'Nonsync, Gated';               # Nonsync, Gated
		($xlate_rec_w_spaces = $xlate_attr_rec) && ($xlate_rec_w_spaces =~ s/,//g);
		($pin_mode_attrs[0] eq 'Droff') && ($xlate_rec_w_spaces = 'Mcm Doff Dtrue Dnorm Rz Droff Nonsync Gated');
		$events = $drv_tbl{$xlate_rec_w_spaces};
		($events eq '') && print "ERROR: No match on drive waveform - $signal, $alias_pair, $xlate_attr_rec\n";
#		$xlate_attr_rec .= ', '.$pin_mode_attrs[1];             # Norm
#		$xlate_attr_rec .= ', '.$pin_mode_attrs[2];             # Lnorm
#		$xlate_attr_rec .= ', '.'CmpNonmuxed, CmpSingle, DrvNonmuxed, DrvSingle';
#		#d print "$xlate_attr_rec\n$events\n";
#R3     print EVA "\t\t\tMode = ($xlate_attr_rec);\n";

		print EVA "\t\tDrive {\n";

        if ($alias_0 eq '') { print EVA "\t\t\tData 1;\n"; } elsif
           ($alias_1 eq '') { print EVA "\t\t\tData 0;\n"; } else
                            { print EVA "\t\t\tData 0\/1;\n"; }
        ($format_attrs[0] eq 'DROFF') ? (print EVA "\t\t\tEnable False;\n") : (print EVA "\t\t\tEnable True;\n");

#		$ts_drive_formats = "$format_p0{$format_attrs[0]} $format_p1a{$format_attrs[1]} $format_p2{$format_attrs[2]} $format_p1{$format_attrs[1]}";
		$ts_drive_formats = "Mcm, $format_p1a{$format_attrs[1]}, $format_p2{$format_attrs[2]}, $format_p1{$format_attrs[1]}";
		print EVA "\t\t\tFormat \"$ts_drive_formats\";\n";
#R3     $enum = 0;
		$values =~ s/(\d+)([munp]?)s/$1\l$2\uS/ig;			    # map x.xxxns to x.xxxnS
		@values = split (/,/, '0nS,'.$values);
		$events =~ s/UnknownPrevious.\d+\s*//;	                # remove event 0
		print EVA "\t\t\tWaveform {\n";
		while ($events =~ s/([^\.]+)\.(\w+) *//) {
#R3         (!$marker_num) && $enum && last;	# exit if a 'NoState' occurs after event 0
#R3         print EVA "\t\t\tDrive[", $enum, "] { State = $state_name; }\n";
#R3         ($marker_num) && push (@time_values, join (',', $row_num,'D',$enum,$values[$marker_num]));
#R3         $enum++;
			## print EVA "\t\t\tDrive[", $enum, "] { State = $1; }\n";
			## push (@time_values, join (',', $row_num,'D',$enum++,$values[$2]));
			$state_name = $1; $marker_num = $2;
			($marker_num) || last;	# exit if a 'NoState' occurs after event 0
			print EVA "\t\t\t\t$state_name @ \"$values[$marker_num]\";\n";
		}
#		print EVA "\t\t}}\n";    # end Waveform, Drive
		print EVA "\t\t\t}\n";                                  # end Waveform
		print EVA "\t\t\tControl \"Mcm, $pin_mode_attrs[0], Nonsync, Gated\";\n";
		print EVA "\t\t}\n";                                    # end Drive

		# create WFT Compare events
		local ($ts_compare_formats);
		$xlate_attr_rec = 'Mcm';
		$xlate_attr_rec .= ' '.$format_p5{$format_attrs[5]};	# Ctrue
		$xlate_attr_rec .= ' '.$format_p4{$format_attrs[4]};	# Ct1
		$xlate_attr_rec .= ' '.$format_p3{$format_attrs[3]};	# Edge
		$xlate_attr_rec .= ($pin_mode_attrs[1] eq 'Error_Mask') ? ' Norm' :  ' '.$pin_mode_attrs[1];
		($pin_mode_attrs[1] eq 'Mask') && ($xlate_attr_rec = 'Mcm Ctrue Cnorm Active window Error Mask');
		$events = $cmp_tbl{$xlate_attr_rec};
		($events eq '') && print "ERROR: No match on compare waveform - $signal, $alias_pair, $xlate_attr_rec\n";
#		#d print "$xlate_attr_rec\n$events\n";
#		$xlate_attr_rec =~ s/ /, /g;

		print EVA "\t\tCompare {\n";

        if ($alias_0 eq '') { print EVA "\t\t\tData 1;\n"; } elsif
           ($alias_1 eq '') { print EVA "\t\t\tData 0;\n"; } else
                            { print EVA "\t\t\tData 0\/1;\n"; }
        ($format_attrs[4] eq 'BOTH') ? (print EVA "\t\t\tEnable False;\n") : (print EVA "\t\t\tEnable True;\n");

#		($pin_mode_attrs[1] eq 'Mask') && (print EVA "\t\t\tControl \"Error_Mask\";\n");
#		$ts_compare_formats = "$format_p5{$format_attrs[5]} $format_p4{$format_attrs[4]}";
		$ts_compare_formats = "Mcm, $format_p5{$format_attrs[5]}, $format_p4{$format_attrs[4]}";
		(($format_p3{$format_attrs[3]} eq 'Active window') && ($ts_compare_formats .= 'Active_window'))
		|| (($format_p3{$format_attrs[3]} eq 'Float window') && ($ts_compare_formats .= 'Float_window'))
		|| (($format_p3{$format_attrs[3]} eq 'Active edge') && ($ts_compare_formats .= 'Active_edge'));
		print EVA "\t\t\tFormat \"$ts_compare_formats\";\n";

#R3     $enum = 0;
		$events =~ s/NoState.\d+\s*//;                          # remove event 0
		print EVA "\t\t\tWaveform {\n";
		while ($events =~ s/([^\.]+)\.(\w+) *//) {
#R3         (!$marker_num) && $enum && last;	# exit if a 'NoState' occurs after event 0
#R3         print EVA "\t\t\tCompare[", $enum, "] { State = $state_name; }\n";
#R3         ($marker_num) && push (@time_values, join (',', $row_num,'C',$enum,$values[$marker_num]));
#R3         $enum++;
			$state_name = $1;
            $marker_num = $2;
			($marker_num) || last;	# exit if a 'NoState' occurs after event 0
			print EVA "\t\t\t\t$state_name @ \"$values[$marker_num]\";\n";
		}
#		print EVA "\t}}}\n";	# end Waveform, Compare, Cell
		print EVA "\t\t\t}\n";                                  # end Waveform
		print EVA "\t\t\tControl \"Mcm, $pin_mode_attrs[1], $pin_mode_attrs[2]\";\n";
		print EVA "\t\t}\n";                                    # end Compare
		print EVA "\t}\n";                                      # end Cell
#		$row_num++;
	}
	print EVA "}\n";
} # end of create_wft

$result = 1;    # Return flag for require()
