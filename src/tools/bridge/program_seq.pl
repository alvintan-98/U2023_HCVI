#static char *SCCS = "@(#) 8/5/94 8.5 program_seq.pl LTX";

# -------------------------------------------------------------------------
# File name: program_seq.pl
# Purpose: To process the Program_Sequence, Test names and Bins of
#          a Pascal .test program.
# Main program module: PascalBridge
# History:
#   12/20/92 -tt- Original program
#	05/24/93 -tt- Many changes in checkout for Rev 1.
#	05/24/93 -tt- Many changes in checkout for Rev 1.
#   08/05/94 -wmk- Changed PortExpr from TRUE/FALSE to PASS/FAIL.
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
# -------------------------------------------------------------------------

#t &do_program_seq;

# -------------------------------------------------------------------------
# Process the PROGRAM_SEQ data and create the Flow Object
# -------------------------------------------------------------------------
sub do_program_seq {
local ( $Fnode, $Pnode, $bin_name, $bin_num, $bin_rec, $bin_state, $condition, $ev_node_num, $ev_x_coord,
        $ev_y_coord, $new_node_id, $next_pa, $node_id, $nodes, $pa_num, $port_avail, $ports_avail, $test,
	$test_name, $test_states, $tnum, $x_coord, $y_coord,
        @bin_recs, @new_port, @new_ports_avail, @ports_avail, @test_names, @tests_bin_rec, @tests_port_avail);

#t-------------------------------------------------------------------------
#tTest setup conditions:
#t-------------------------------------------------------------------------
#t @bin_recs = ('111X1:Bin1:1:P', 'XX111:Bin2:6:F', '1X11X:Bin3:19:P');
#t @test_names = ('Test1', 'Test2', 'Test3', 'Test4', 'Test5');

# -------------------------------------------------------------------------
# Record Structures:
# -------------------------------------------------------------------------
# $bin_recs[#] - List of bin records derived from the list of required tests to satisfy the bin
#	'110XX01:<bin_name>:<bin_num>:[PF]'
#	test states = 1 - Pass, 0 - Fail, X - Don't care
#	bin-name = software name of the resultant bin
#
# $test_names[#] - List of test names in the same order as the test states in the bin_recs
#
# $ports_avail[#] - List of open ports in the flow structure to which new paths may attach
#	'X1XX1:[PF]:x,y'
#	P = the available port is for the Pass condition
#	F = the available port is for the Fail condition
#	x,y = the x/y coordinates of the node to be used as an index into $nodes
#
# $nodes{node_id} - Array of flow nodes linked by their x/y coords by the associative array index
#	'<test-name>:<Pnode>:<Fnode>:<ev_node_number>'
#	'__BIN__<bin-name>:<bin_num>:[PF]:<ev_node_number>'
#	Pnode, Fnode = x,y coordinates as in the $ports_avail record
#	ev_node_number = Sequentially assigned numbers for creating enVision nodes

# -------------------------------------------------------------------------
# Set up initial conditions
# -------------------------------------------------------------------------
&prepare_ps_data;
$nodes{0} = '::';
#t @ports_avail = ('XXXXX:P:0');	# this works for a case of 5 tests only
$port_avail = ':P:0';
foreach $test_name (@test_names) { substr ($port_avail, 0, 0) = 'X'; }
@ports_avail = ($port_avail);
$x_coord = 1;

# -------------------------------------------------------------------------
# Create the $nodes associative array for the flow
# -------------------------------------------------------------------------

# Process each bin record
foreach $bin_rec (@bin_recs) {
	$y_coord = 0;

	# Compare the current bin record to each unattached port in the flow
	for ($pa_num=0; $pa_num<=$#ports_avail; $pa_num++) {
		$port_avail = $ports_avail[$pa_num];
		#d print 'pa_num=', $pa_num, ' of ', $#ports_avail, ' ', $port_avail, ', ', $bin_rec, "\n";
		($_, $bin_name, $bin_num, $bin_state) = split (/:/, $bin_rec);
		@tests_bin_rec = split (//, $_);
		#d foreach $test (@tests_bin_rec) { print $test, '.'; } print "\n";
		($_, $condition, $node_id) = split (/:/, $port_avail);
		@tests_port_avail = split (//, $_);

		# Compare bin record vs port available record to see if a new flow node is required
		#d foreach $test (@tests_port_avail) { print $test, '.'; } print "\n";
		for ($tnum=0; $tnum<$#tests_bin_rec+1; $tnum++) {
			$_ = join ('', $tests_port_avail[$tnum], $tests_bin_rec[$tnum]);
			#d print $tnum, ' ', $_, "\n";
			if ($_ =~ /(01|10)/) { $next_pa = 1; last; }	# no match, go to next port avail record
		}
		if ($next_pa) { $next_pa = 0; next; }	# go to next port avail record
		splice (@ports_avail, $pa_num, 1);	# remove this entry from ports available list
		$pa_num--;				# decrement to point to the next undeleted port available record

		# Point the available node to the new flow path
		$_ = $nodes{$node_id};
		($test_name, $Pnode, $Fnode) = split (/:/);
		$new_node_id = join (',', $x_coord, $y_coord);
		if (($condition = 'P') && (! $Pnode)) {
			$nodes{$node_id} = join (':', $test_name, $new_node_id, $Fnode);
		}
		elsif (($condition = 'F') && (! $Fnode)) {
			$nodes{$node_id} = join (':', $test_name, $Pnode, $new_node_id);
		}
		else { print "Internal data fault\n"; }

		# Create the flow nodes that make up this flow path
		@new_port = @tests_port_avail;
		for ($tnum=0; $tnum<$#tests_bin_rec+1; $tnum++) {
			if ($tests_bin_rec[$tnum] =~ /([01])/) { $new_port[$tnum] = $1; }
			$_ = join ('', $tests_port_avail[$tnum], $tests_bin_rec[$tnum]);

			# Create a node with a fail exit port
			if ($_ =~ /X0/) {
				$new_node_id = join (',', $x_coord, $y_coord);
				$nodes{$new_node_id} = join ('', $test_names[$tnum], '::', $x_coord, ',', $y_coord+1);
				#d print $new_node_id, '=', $nodes{$new_node_id}, "\n";
				# Create a new entry in nodes_avail
				$new_port[$tnum] = '1';
				push (@new_ports_avail, join ('', @new_port, ':P:', $x_coord, ',', $y_coord));
				$new_port[$tnum] = '0';
				$y_coord++;
			}
			# Create a node with a pass exit port
			elsif ($_ =~ /X1/) {
				$new_node_id = join (',', $x_coord, $y_coord);
				$nodes{$new_node_id} = join ('', $test_names[$tnum], ':', $x_coord, ',', $y_coord+1, ':');
				#d print $new_node_id, '=', $nodes{$new_node_id}, "\n";
				# Create a new entry in nodes_avail
				$new_port[$tnum] = '0';
				push (@new_ports_avail, join ('', @new_port, ':F:', $x_coord, ',', $y_coord));
				$new_port[$tnum] = '1';
				$y_coord++;
			}
		}
		# Create a bin at the end of the new flow path
		$node_id = join ('', $x_coord, ',', $y_coord++);
		$nodes{$node_id} = join ('', '__BIN__', $bin_name, ':', $bin_num, ':', $bin_state);
		#d print $node_id, '=', $nodes{$node_id}, "\n";
	}
	# Add any new port records to the ports_avail list
	while ($#new_ports_avail >= 0) {
		$new_port = pop (@new_ports_avail);
		#d print 'New port_avail ', $new_port, "\n";
		push (@ports_avail, $new_port);
	}
	$x_coord++;
}

# Assign the enVision object node numbers
$ev_node_num = 0;
foreach $node_id (sort keys %nodes) {
	$_ = $nodes{$node_id};
	$nodes{$node_id} = join (':', $_, $ev_node_num++);
	}

print "\nFlow:\n";
foreach $node_id (sort keys %nodes) {
	$nodes{$node_id} =~ /(.*):(.*):(.*):(.*)/;
	printf ("%7s %-30s %6s %6s %3s\n", $node_id, $1, $2, $3, $4);
}

# -------------------------------------------------------------------------
# Create the enVision file for the Flow Object
# -------------------------------------------------------------------------
#t open (EVA, ">test_flow.eva");
#t print EVA 'enVision:"bl7:relx.y"; /* x.y */', "\n";

foreach $test_name (@test_names) {
	($symbol_table{$test_name}++) && print "Warning: Symbol '$test_name' is used multiple times\n";
	print EVA 'Test ', $test_name, " {\n",
		"\t", 'LoopExpr = Expr {String = "FALSE";}', "\n",
		"\t", 'LoopNotify = True; LoopDepth = Outside; ', "\n",
		"\t", 'PortExpr[0] = Expr { String = "', $test_name, '.Result = tm_rslt:PASS"; }', "\n",
		"\t", 'PortExpr[1] = Expr { String = "', $test_name, '.Result = tm_rslt:FAIL"; }', "\n",
		# "\t", 'PortExpr[0] = Expr {String = "TRUE";}', "\n",
		# "\t", 'PortExpr[1] = Expr {String = "FALSE";}', "\n",
		"}\n";
	}

$flow_name = 'FLOW';
($symbol_table{$flow_name}++) && print "Warning: Symbol '$flow_name' is used multiple times\n";
print EVA "Flow  $flow_name  {\n";
print EVA "\t", 'LoopExpr = Expr { String = "FALSE"; Type = BOOLEAN; } ';
print EVA 'LoopNotify = False; ', "\n";
foreach $node_id (sort keys %nodes) {
	($test_name, $Pnode, $Fnode, $ev_node_num) = split (/:/, $nodes{$node_id});
	($x_coord, $y_coord) = split (/,/, $node_id);
	$ev_x_coord = $x_coord * 240;
	$ev_y_coord = $y_coord * 180;

	# Process the StartTest node
	if ($node_id == 0) {
		print EVA "\t", 'Node[', $ev_node_num, '] = StartNode {';
		print EVA 'XCoord = (', $ev_x_coord, ',', $ev_y_coord, '); ';
		#? print EVA 'Interval = Expr { String = "#"; Value = 0; Mode = Output; } ';
		#? print EVA 'Time = Expr { String = "#"; Value = 0; Mode = Output; }';
		print EVA 'Port[0] { ';
		$nodes{$Pnode} =~ /.*:(.*)/;
		print EVA 'To = ', $1, ';';
		#? print EVA 'Interval = Expr { String = "#"; Value = 0; Mode = Output; }', "\n";
		#? print EVA 'PortAction = Expr { }', "\n";
		print EVA '}'; # end of Port
		print EVA ' }', "\n";      # end of Node
	}
	# Process each bin node
	elsif ($test_name =~ /^__BIN__/) {
		print EVA "\t", 'Node[', $ev_node_num, '] = Bin {';
		print EVA 'XCoord = (', $ev_x_coord, ',', $ev_y_coord, '); ';
		#? print EVA 'Interval = Expr { String = "#"; Value = 0; Mode = Output; }';
		#? print EVA 'Time = Expr { String = "#"; Value = 0; Mode = Output; }';
		#? print EVA 'Port[0] {';
		#? print EVA 'Interval = Expr { String = "#"; Value = 0; Mode = Output; }';
		#? print EVA 'PortAction = Expr { }';
		#? print EVA '}';	# end of Port
		$Pnode =~ s/^$/999/;
		print EVA 'Number = ', $Pnode, ';';	# Note - $Pnode contains the bin number
		print EVA '}', "\n";	# end of Node
	}
	# Process each test node
	else {
		print EVA "\t", 'Node[', $ev_node_num, '] = FlowNode {';
		print EVA 'XCoord = (', $ev_x_coord, ',', $ev_y_coord, '); ';
		#? print EVA 'Interval = Expr { String = "#"; Value = 0; Mode = Output;} ';
		#? print EVA 'Time = Expr { String = "#"; Value = 0; Mode = Output;} ';
		if ($Pnode) {
			print EVA 'Port[0] {';
			$nodes{$Pnode} =~ /.*:(.*)/;
			print EVA 'To = ', $1, ";";
			#? print EVA 'Interval = Expr { String = "#"; Value = 0; Mode = Output;} ';
			#? print EVA 'PortAction = Expr { } ';
			print EVA '} '; # end of Port
		}
		if ($Fnode) {
			print EVA 'Port[1] {';
			$nodes{$Fnode} =~ /.*:(.*)/;
			print EVA 'To = ', $1, ";";
			#? print EVA 'Interval = Expr { String = "#"; Value = 0; Mode = Output; }';
			#? print EVA 'PortAction = Expr { } ';
			print EVA '} '; # end of Port
		}
		print EVA 'Exec = ', $test_name, ';';
		print EVA '}', "\n";      # end of Node
	}
}
print EVA "\t", 'OnStart = Node[0];', "\n";
print EVA "}\n";	# end of Flow

# Create the Test Program section of the enVision file
$_ = $main_program; s/\..*//;	# remove the file name extension '.test'
($symbol_table{$_}++) && print "Warning: Symbol '$_' is used multiple times\n";
print EVA "TestProg $_ {\n",
	"\t", 'ParamCheck = 0;', "\n";
foreach $bin_rec (@bin_recs) {
	($test_states, $bin_name, $bin_num, $bin_state) = split (/:/, $bin_rec);
	$bin_num =~ s/^$/999/;
	$bin_name =~ s/^$/No_Name/;
	print EVA "\t", 'Bin[', $bin_num, '] {',
		'Name = ', $bin_name, '; ',
		'CheckOverFlow = True;', ' ';
	if ($bin_state =~ /P/) { print EVA 'Color = 0;'; }
	else { print EVA 'Color = 2;'; }
	print EVA "}\n";	# end of Bin
}
if ($adapterboard_name) { print EVA "\t", 'AdapterBoard = ', $adapterboard_name, ";\n"; }
if ($flow_name) { print EVA "\t", 'Flow = ', $flow_name, ";\n"; }
print EVA "\tTrigger = TRIGGER;\n";
print EVA "}\n";	# end of TestProg
}	# end do_program_seq


# -------------------------------------------------------------------------
# Convert the BIN_LIST and PROGRAM_SEQ data into format for do_program_seq
# -------------------------------------------------------------------------
sub prepare_ps_data {
local ($bin_condition, $bin_index, $bin_name, $bin_nums, $bin_rec, $bl_rec, $ps_rec, $test,
	$test_condition, $test_num, $test_nums, $test_state_template, $test_states, $tests,
	@bl_recs, @ps_recs, @test_states, @tests);

#t-------------------------------------------------------------------------
#tTest setup conditions:
#t-------------------------------------------------------------------------
#t $bin_list = 
#t "Pass_All_tests     = 1;\n Fail_Opens_shorts  = 2;\n Fail_Basic_function= 3;\n Fail_AC_function   = 4;\n Fail_Standby_power = 5;\n Fail_Input_leakage = 6;\n";
#t 
#t $program_seq = 
#t "Pass_All_tests : Opens_Shorts,\n Basic_Function,\n AC_Function,\n Standby_Power_Current,\n Input_Leakage;\n \\Fail_Opens_shorts:   \\Opens_Shorts;\n \\Fail_Basic_function: \\Basic_Function;\n \\Fail_Ac_function:    \\AC_Function;\n \\Fail_Standby_power:  \\Standby_Power_Current;\n \\Fail_Input_leakage:  \\Input_Leakage;\n end;\n if loop_entire_program then power_down;\n until not loop_entire_program;\n end.\n";
#t 
#t print "\n*** BIN LIST ***\n", $bin_list, "\n";
#t print "\n*** PROGRAM_SEQ ***\n", $program_seq, "\n";

# Create an array of bin list numbers indexed by the bin name
$bin_list =~ s/\n//g;
$bin_list =~ s/\s//g;
$bin_list =~ s/(.*)/\U$1/;       # map to upper case
@bl_recs = split (/;/, $bin_list);
foreach $bl_rec (@bl_recs) {
	($bin_name, $bin_num) = split (/=/, $bl_rec);
	#d print $bin_name, "\t", $bin_num, "\n";
	$bin_nums{$bin_name} = $bin_num;
}

# Create an array of test numbers indexed by the test name and the @test_names array
$test_num = 0;
$program_seq =~ s/\n//g;
$program_seq =~ s/\s//g;
$program_seq =~ s/(.*)/\U$1/;       # map to upper case
@ps_recs = split (/;/, $program_seq);
foreach $ps_rec (@ps_recs) {
	($bin_name, $tests) = split (/:/, $ps_rec);
	if ($bin_name =~ /END$/) { last; }
	@tests = split (/,/, $tests);
	foreach $test (@tests) {
		#d print $bin_name, "\t", $test, "\n";
		$test =~ s/\\//;
		if (length ($test_nums{$test}) == 0) {
			$test_nums{$test} = $test_num++;
			push (@test_names, $test);
		}
	}
}

# Create the test state template of the same length as the number of tests
foreach $test (sort keys %test_nums) {
	#d print $test_nums{$test}, "\t", $test, "\n";
	push (@test_states, 'X');
}
$test_state_template = join ('', @test_states);

# Create the @bin_recs array
$bin_index = 0;
foreach $ps_rec (@ps_recs) {
        ($bin_name, $tests) = split (/:/, $ps_rec);
        if ($bin_name =~ /END$/) { last; }
	@test_states = split (//, $test_state_template);
	@tests = split (/,/, $tests);
	$bin_condition = ($bin_name =~ s/\\//) ? 'F': 'P';
	foreach $test (@tests) {
		$test_condition = ($test =~ s/\\//) ? '0': '1';
		$test_states[$test_nums{$test}] = $test_condition;
	}
	$bin_recs[$bin_index++] = join (':', join ('', @test_states), $bin_name, $bin_nums{$bin_name}, $bin_condition);
}
#d for ($test_num=0; $test_num<=$#test_names; $test_num++) { print $test_num, "\t", $test_names[$test_num], "\n"; }
#d foreach $bin_rec (@bin_recs) { print $bin_rec, "\n"; }

}	# end of sub prepare_ps_data

$result = 1;	# Return flag for require()

