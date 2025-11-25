#!/usr/bin/perl
#
#  #!/opt/GNUperl5/bin/perl
#
# By: Henk Zantman
# Module: dir_walk
# Created: May 28, 1997
# Description:
#
#   This perl script walks a given directory tree and opens each ascii file
#   and echo's any found search string.
#
#   Usage:
#    dir_walk.pl <start_dir> <"search string">

use strict;

my $number_args = $#ARGV + 1;

my $file_name = "";
my $start_time = 0.0;
my $stop_time = 0.0;
my $delta_time = 0.0;
my $stack_level = 0;
my $string = "";
my $last_row_was_setup_ramp_info = 0;
my $last_string = "";
my $source_line_counter = 1;
my $dest_line_counter = 0;

my $test_name = "";
my $cpp_name = "";

my $waveform_name = "";
my $num_steps = 0;
my $step_delay = 0.0;
my $start_ramp = 0.0;
my $stop_ramp = 0.0;
my $stop_when_found = 0;
my $waveform_soure_type = "";
my $pwr_pin_name = "";
my $pwr_pin_instrument = "";
my $dig_pin_name = "";
my $dig_state = "";


sub parse_ramps {

    open (FH, '<', $file_name) or die $!;
    while(<FH>) {
	if ($dest_line_counter eq 0) {
	    printf ("Token,Ref Line Counter,Start (ms),Stop (ms),Test Time (ms),Test,C++ Routine,Wave Name,Source (V or I),Ramp Start,Ramp Stop,Num Steps,Step Size (mV or mA),Step Delay (us),Stop When Found,Time Per Ramp Step (us),Ramp Rate (KHz),VI Instr,Pwr Pin Name,Digital Pin Name,Digital Edge\n");
	    $dest_line_counter = 2;
	}

	if (/(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+),\s+(.*),/) {
	    $string = $5;

	    if ($string =~ /RampSetupInfo/) {
		# skip this enry
	    }
	    else {
		$start_time =  $1;
		$stop_time =   $2;
		$delta_time =  $3;
		$stack_level = $4;
		#printf ("LINE,%.2f,%.2f,%.2f,%d,%s \n", $start_time, $stop_time, $delta_time, $stack_level, $string);
	    }
	}

	# Process rows with test context
	# ------------------------------
	if ($string =~ /Test:\s+(\S+)\s+\[Execute Test Method\]/) {
	    $test_name = $1;
	    #printf ("TEST,%d,%.2f,%.2f,%.2f,%s \n", $source_line_counter, $start_time, $stop_time, $delta_time, $test_name);
	    #$dest_line_counter++;
	}

	# Process rows with c++ code
	# ------------------------------
	if ($string =~ /Execute\s+\[(\S+)\]/) {
	    $cpp_name = $1;
	    printf ("C++,%d,%.2f,%.2f,%.2f,%s,%s\n", $source_line_counter, $start_time, $stop_time, $delta_time, $test_name, $cpp_name);
	    $dest_line_counter++;
	}

	# Process rows with "RampSetupInfo"
	# ---------------------------------
	if ($string =~ /RampSetupInfo\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)/) {
	    $waveform_name =       $1;
	    $num_steps =           $2;
	    $step_delay =          $3;
	    $start_ramp =          $4;
	    $stop_ramp =           $5;
	    $stop_when_found =     $6;
	    $waveform_soure_type = $7;
	    $pwr_pin_name =        $8;
	    $pwr_pin_instrument =  $9;
	    $dig_pin_name =        $10;
	    $dig_state =           $11;

	    $waveform_soure_type =~ s/I/A/; #show supply current as 'A' vs 'I'

	    #	printf ("RAMP_INFO,%.2f,%.2f,%.2f,%d,%s,%d,%.2f,%.2f,%.2f,%s,%s,%s,%s,%s,%s\n",
	    #		$start_time, $stop_time, $delta_time, $stack_level,
	    #		$waveform_name,
	    #		$num_steps,
	    #		$step_delay,
	    #		$start_ramp,
	    #		$stop_ramp,
	    #		$stop_when_found,
	    #		$waveform_soure_type,
	    #		$pwr_pin_name,
	    #		$pwr_pin_instrument,
	    #		$dig_pin_name,
	    #		$dig_state);

	    $last_row_was_setup_ramp_info = 1;
	}

	# Process rows with "MeasureThreshold" and-or "Fpvi_thr_tests"
	# ------------------------------------------------------------
	if ((($string =~ /MeasureThreshold/) || ($string =~ /Fpvi_thr_tests/)) && ($last_row_was_setup_ramp_info eq 1)) {
	    #	printf ("RAMP,%d,%.8f,%.2f,%.2f,%s,%s,%s,%d,%f,%.4f,%.4f,%s,%s,%s,%s,%s,%s,=(E$dest_line_counter / I$dest_line_counter)*1000,=(1/S$dest_line_counter)*1000\n",
	    #		$source_line_counter, $start_time, $stop_time, $delta_time,
	    #		$test_name,
	    #		$cpp_name,
	    #		$waveform_name,
	    #		$num_steps,
	    #		($step_delay * 1000000),  # convert sec to us
	    #		$start_ramp,
	    #		$stop_ramp,
	    #		$waveform_soure_type,
	    #		$stop_when_found,
	    #		$pwr_pin_name,
	    #		$pwr_pin_instrument,
	    #		$dig_pin_name,
	    #		$dig_state);

	    my $step_delay_us = $step_delay * 1000000;
	    my $time_per_ramp_step = "=(E$dest_line_counter / L$dest_line_counter)*1000";
	    my $ramp_rate = "=(1/P$dest_line_counter)*1000";
	    if ($stop_when_found =~ /TRUE/) {
		$time_per_ramp_step = "=N$dest_line_counter+75";
		$ramp_rate = "=(1/P$dest_line_counter)*1000";
	    }
	    printf ("RAMP,$source_line_counter,$start_time,$stop_time,$delta_time,$test_name,$cpp_name,$waveform_name,$waveform_soure_type,$start_ramp,$stop_ramp,$num_steps,=(K$dest_line_counter-J$dest_line_counter) * 1000 / L$dest_line_counter,$step_delay_us,$stop_when_found,$time_per_ramp_step,$ramp_rate,$pwr_pin_instrument,$pwr_pin_name,$dig_pin_name,$dig_state\n");

	    $last_row_was_setup_ramp_info = 0;
	    $dest_line_counter++;
	}

	$last_string = $string;
	$source_line_counter++;
    }
}

sub force_v () {
    $source_line_counter = 1;
    open (FH, '<', $file_name) or die $!;
    while(<FH>) {
	if (/(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+),\s+(.*),/) {
	    $start_time =  $1;
	    $stop_time =   $2;
	    $delta_time =  $3;
	    $stack_level = $4;
	    $string = $5;

	    if ($string =~ /PMICCHANNEL::ForcePins\(.+\:\:(.+)/) {
		$pwr_pin_instrument = $1;
		#printf ("LINE,%.2f,%.2f,%.2f,%d,%s, :: %s \n", $start_time, $stop_time, $delta_time, $stack_level, $string, $pwr_pin_instrument);
	    }
	    if (($pwr_pin_instrument ne "") && ($string =~ /UTL::UTL_VI::ForceV\(/)) {
		printf ("FORCE_V,$source_line_counter,%.2f,%.2f,%.2f,%s \n", $start_time, $stop_time, $delta_time, $pwr_pin_instrument);
		$pwr_pin_instrument = "";
	    }
	}
	$source_line_counter++;
    }
}

sub pmic_lib () {
    my $test_stack_level = -1;
    my $pmic_stack_level = -1;
    my $pmic_method_name = "";
    my $ctest_time_pmic = 0.0;
    my $ctest_time_non_pmic = 0.0;
    my $counter_pmic = 0;
    my $counter_non_pmic = 0;
    $source_line_counter = 1;

    open (FH, '<', $file_name) or die $!;
    printf ("Key,Src Line #,Name,TT,Stack Level,Key,Src Line #,Num UTL Driver Calls,TT,,,PMIC Overhead,PMIC Efficiency\n");
    $dest_line_counter = 2; # line #1 is the header above

    while(<FH>) {
	if (/(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+),\s+(.*),/) {
	    $start_time =  $1;
	    $stop_time =   $2;
	    $delta_time =  $3;
	    $stack_level = $4;
	    $string = $5;

	    # end of Test context
	    if (($test_stack_level ne -1) && ($stack_level <= $test_stack_level)) {
		#printf ("OUT,  $source_line_counter, %.3f, %.3f, %d, %d\n", $ctest_time_non_pmic, $ctest_time_pmic, $counter_non_pmic, $counter_pmic);
		printf ("OUT,$source_line_counter,%d,%.3f\n", $counter_non_pmic, $ctest_time_non_pmic);
                $test_stack_level = -1;
		$pmic_stack_level = -1;
		$ctest_time_non_pmic = 0.0;
		$counter_non_pmic = 0;
		$ctest_time_pmic = 0.0;
		$counter_pmic = 0;
		$dest_line_counter++;
	    }

	    # identify the beginning of a test
	    if ($string =~ /^\s*UTL::TMResultM\s+(\w+)\s*\(/) {
		$test_name = $1;
                $pmic_stack_level = -1;
		$test_stack_level = $stack_level;
		$ctest_time_pmic = 0.0;
		$ctest_time_non_pmic = 0.0;
		printf ("TEST,$source_line_counter,%s,%.3f,%d\n", $test_name, $delta_time, $test_stack_level);
		$dest_line_counter++;
	    }





	    # end of PMIC context
	    if (($pmic_stack_level ne -1) && ($stack_level <= $pmic_stack_level)) {
                $pmic_stack_level = -1;
		printf ("IN,$source_line_counter,%d,%.3f,,,=D$dest_line_counter-I$dest_line_counter,=if(H$dest_line_counter<>0!!100%-(D$dest_line_counter-I$dest_line_counter)/D$dest_line_counter!!\"\")\n", $counter_pmic, $ctest_time_pmic);
		$ctest_time_pmic = 0.0;
		$counter_pmic = 0;
		$dest_line_counter++;
	    }


	    # start of a PMIC context
	    if (($pmic_stack_level eq -1) && ($string =~ /(PMIC\w*::\w+)\s*\(/)) {
		$pmic_method_name = $1;
		$pmic_stack_level = $stack_level;
		printf ("PMIC,$source_line_counter,%s,%.3f,%d,", $pmic_method_name, $delta_time, $pmic_stack_level);
	    }



	    # identify a UTL driver call outside PMIC context
	    if (($pmic_stack_level eq -1) && ($string =~ /UTL::UTL_(\w+::\w+)\s*\(/)) {
		$ctest_time_non_pmic += $delta_time;
		$counter_non_pmic++;
	    }

	    # identify a UTL driver call inside a PMIC context
	    if (($pmic_stack_level ne -1) && ($string =~ /UTL::UTL_(\w+::\w+)\s*\(/)) {
		if (($string =~ /static double UTL::UTL_MATH::Abs\(double\)/) && ($delta_time == 0.00)) {
		    # filter out "static double UTL::UTL_MATH::Abs(double)" with a test time of 0.00
		    # print ("\n\nEXIT - $_");
		    # exit;
		}
		else {
		    $ctest_time_pmic += $delta_time;
		    $counter_pmic++;
		}
	    }
		


	}
	$source_line_counter++;
    }
}

sub by_instr_OLD () {
    my $test_stack_level = -1;
    my $pwr_set_at_stack_level = 1;
    my $prev_pwr_pin_instrument = "";
    my $pmic_method_name = "";
    my $method_name = "";
    my %values;

    $source_line_counter = 1;
    open (FH, '<', $file_name) or die $!;
    $dest_line_counter = 2; # line #1 is the header above

    while(<FH>) {
	if (/(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+),\s+(.*),/) {
	    $start_time =  $1;
	    $stop_time =   $2;
	    $delta_time =  $3;
	    $stack_level = $4;
	    $string = $5;

	    if (($string =~ (/\:\:(HDVI|VIS16|QFVI)/)) || ($string =~ (/(Fpvi_thr_tests)/))) {
		$prev_pwr_pin_instrument = $pwr_pin_instrument;
		$pwr_pin_instrument = $1;
		$pwr_pin_instrument =~ s/Fpvi_thr_tests/FPVI/;
		$pwr_pin_instrument =~ s/QFVI/FPVI/;

		if ($pwr_pin_instrument ne $prev_pwr_pin_instrument) {
		    #print ("$source_line_counter, previous: $prev_pwr_pin_instrument, current: $pwr_pin_instrument, stack: $stack_level\n");

#		    if ($stack_level > $pwr_set_at_stack_level) {
#			print ("$source_line_counter:   stack level: $pwr_set_at_stack_level, $stack_level\n");
#		    }

		    $prev_pwr_pin_instrument = $pwr_pin_instrument;
		    $pwr_set_at_stack_level = $stack_level;
		}
	    }


	    if ($string =~ /UTL\:\:UTL_VI\:\:(\w+)/) {
		my $instr_name = $pwr_pin_instrument;
		#$instr_name = "ALL";
		$method_name = $1;
		#print ("$source_line_counter,$instr_name,$method_name,$delta_time\n");
		if (defined $values{$instr_name}{$method_name}{"min"}) {
		    if ($delta_time < $values{$instr_name}{$method_name}{"min"}) {
			$values{$instr_name}{$method_name}{"min"} = $delta_time;
		    }
		}
		else {
		    $values{$instr_name}{$method_name}{"min"} = $delta_time;
		}


		if (defined $values{$instr_name}{$method_name}{"max"}) {
		    if ($delta_time > $values{$instr_name}{$method_name}{"max"}) {
			$values{$instr_name}{$method_name}{"max"} = $delta_time;
		    }
		}
		else {
		    $values{$instr_name}{$method_name}{"max"} = $delta_time;
		}

		$values{$instr_name}{$method_name}{"counter"} += 1;
		$values{$instr_name}{$method_name}{"total_time"} += $delta_time;

	    }

	}
	$source_line_counter++;
    }

    foreach my $instr(keys %values) {
	#print ("instr: $instr\n");
	foreach my $method(keys $values{$instr}) {
	    printf ("$instr,$method,%d,%.3f,%.3f,%.3f\n",
		    $values{$instr}{$method}{"counter"},
		    $values{$instr}{$method}{"min"},
		    $values{$instr}{$method}{"max"},
		    $values{$instr}{$method}{"total_time"});
	}
    }
}

sub by_instr () {
    my $test_stack_level = -1;
    my $prev_pwr_pin_instrument = "";
    my $pmic_method_name = "";
    my $method_name = "";
    my %values;
    my @instrument_names;
    my @instrument_stack;

    $source_line_counter = 1;
    open (FH, '<', $file_name) or die $!;
    $dest_line_counter = 2; # line #1 is the header above
    push (@instrument_names, "NO_CONTEXT");
    push (@instrument_stack, 1);

    while(<FH>) {
	if (/(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+),\s+(.*),/) {
	    $start_time =  $1;
	    $stop_time =   $2;
	    $delta_time =  $3;
	    $stack_level = $4;
	    $string = $5;

	    my $stack_delta = $instrument_stack[$#instrument_stack] - $stack_level;
	    if ($stack_delta > 0) {
		for (my $ii=0; $ii <= $stack_delta; $ii++) {
		    if ($#instrument_names > 0) {
			pop (@instrument_names);
			pop (@instrument_stack);
			#printf ("$source_line_counter -  $stack_level, $instrument_stack[$#instrument_stack], $#instrument_names, $instrument_names[$#instrument_names]\n");
		    }
		    if ($stack_level > $instrument_stack[$#instrument_stack]) {
			last;
		    }
		}
	    }

	    if (($string =~ (/\:\:(HDVI|VIS16|QFVI)/)) || ($string =~ (/(Fpvi_thr_tests)/))) {
		$pwr_pin_instrument = $1;
		$pwr_pin_instrument =~ s/Fpvi_thr_tests/FPVI/;
		$pwr_pin_instrument =~ s/QFVI/FPVI/;

		if ($pwr_pin_instrument ne $instrument_names[$#instrument_names]) {
		    if ($stack_level > $instrument_stack[$#instrument_stack]) {
			push (@instrument_names, $pwr_pin_instrument);
			push (@instrument_stack, $stack_level);
			#printf ("$source_line_counter +  $stack_level, $instrument_stack[$#instrument_stack], $#instrument_names, $instrument_names[$#instrument_names]\n");
		    }
		    else {
			$instrument_names[$#instrument_names] = $pwr_pin_instrument;
			#printf ("$source_line_counter .  $stack_level, $instrument_stack[$#instrument_stack], $#instrument_names, $instrument_names[$#instrument_names]\n");
		    }
		}
	    }

	    #if ($string =~ /UTL\:\:UTL_DIGITAL\:\:(\w+)/) {
	    if ($string =~ /UTL\:\:UTL_VI\:\:(\w+)/) {
	    #if ($string =~ /UTL\:\:(UTL_\w+\:\:\w+)/) {
		my $instr_name = $instrument_names[$#instrument_names];
	        #my $instr_name = "ALL";
		$method_name = $1;
		#print ("$source_line_counter, $instr_name, $method_name, $delta_time\n");
		if (defined $values{$instr_name}{$method_name}{"min"}) {
		    if ($delta_time < $values{$instr_name}{$method_name}{"min"}) {
			$values{$instr_name}{$method_name}{"min"} = $delta_time;
		    }
		}
		else {
		    $values{$instr_name}{$method_name}{"min"} = $delta_time;
		}


		if (defined $values{$instr_name}{$method_name}{"max"}) {
		    if ($delta_time > $values{$instr_name}{$method_name}{"max"}) {
			$values{$instr_name}{$method_name}{"max"} = $delta_time;
		    }
		}
		else {
		    $values{$instr_name}{$method_name}{"max"} = $delta_time;
		}

		$values{$instr_name}{$method_name}{"counter"} += 1;
		$values{$instr_name}{$method_name}{"total_time"} += $delta_time;

	    }

	}
	$source_line_counter++;
    }

    foreach my $instr(keys %values) {
	#print ("instr: $instr\n");
	foreach my $method(keys $values{$instr}) {
	    printf ("$instr,$method,%d,%.3f,%.3f,%.3f\n",
		    $values{$instr}{$method}{"counter"},
		    $values{$instr}{$method}{"min"},
		    $values{$instr}{$method}{"max"},
		    $values{$instr}{$method}{"total_time"});
	}
    }
}

sub by_tmp () {
    my $test_stack_level = -1;
    my $prev_pwr_pin_instrument = "";
    my $pmic_method_name = "";
    my $method_name = "";
    my %values;
    my @instrument_names;
    my @instrument_stack;

    $source_line_counter = 1;
    open (FH, '<', $file_name) or die $!;
    $dest_line_counter = 2; # line #1 is the header above
    push (@instrument_names, "NO_CONTEXT");
    push (@instrument_stack, 1);

    while(<FH>) {
	if (/(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+),\s+(.*),/) {
	    $start_time =  $1;
	    $stop_time =   $2;
	    $delta_time =  $3;
	    $stack_level = $4;
	    $string = $5;

	    my $stack_delta = $instrument_stack[$#instrument_stack] - $stack_level;
	    if ($stack_delta > 0) {
		for (my $ii=0; $ii <= $stack_delta; $ii++) {
		    if ($#instrument_names > 0) {
			pop (@instrument_names);
			pop (@instrument_stack);
			#printf ("$source_line_counter -  $stack_level, $instrument_stack[$#instrument_stack], $#instrument_names, $instrument_names[$#instrument_names]\n");
		    }
		    if ($stack_level > $instrument_stack[$#instrument_stack]) {
			last;
		    }
		}
	    }
	}
	$source_line_counter++;
    }

    foreach my $instr(keys %values) {
	#print ("instr: $instr\n");
	foreach my $method(keys $values{$instr}) {
	    printf ("$instr,$method,%d,%.3f,%.3f,%.3f\n",
		    $values{$instr}{$method}{"counter"},
		    $values{$instr}{$method}{"min"},
		    $values{$instr}{$method}{"max"},
		    $values{$instr}{$method}{"total_time"});
	}
    }
}

sub by_vi_perf_tc () {
    $source_line_counter = 1;
    open (FH, '<', $file_name) or die $!;
    my $num_channels = 0;
    my $channel_type = "";
    my $cpp_method_name = "";
    my $en_sys_dly = "1";
    my $utl_method_name = "";
    my $utl_method_name_prev = "";
    my $stack_level_prev = 0;
    my %values;
    my $time_type = "NONE";
    my $num_samples = -1;
    my $num_averages = -1;

    while(<FH>) {
	if (/(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+\.\d+),\s*(\d+),\s+(.*),/) {
	    $start_time =  $1;
	    $stop_time =   $2;
	    $delta_time =  $3;
	    $stack_level = $4;
	    $string = $5;
	    my $record = 0;

	    if ($string =~ /Test Block \[Ch_(\d)_Type_(\w+)/) {
		$num_channels = $1;
		$channel_type = $2;
		#printf ("LINE %d, %.2f,%.2f,%.2f,%d,%s, num_ch: %d, ch_type: %s\n", $source_line_counter, $start_time, $stop_time, $delta_time, $stack_level, $string, $num_channels, $channel_type);
	    }

	    if ($string =~ /Execute \[(\w+)\]/) {
		$cpp_method_name = $1;
		#printf (" %d Block Execute Method: %s\n", $source_line_counter, $cpp_method_name);
	    }

	    if ($string =~ /UTL\:\:UTL_TIME\:\:EnableSystemDelays/) {
		$en_sys_dly = 1;
	    }

	    if ($string =~ /UTL\:\:UTL_TIME\:\:DisableSystemDelays/) {
		$en_sys_dly = 0;
	    }

	    #if ($string =~ /ProfilerMarker_SetMeasureSamples to\:\s*(\d*)\s+read back\:\s*(\d*)/) {
	    if ($string =~ /_SetMeasureSamples to\:\s*(\d*)\s+read back\:\s*(\d*)/) {
		$num_samples = $2;
		#print "henk num samples: $num_samples, $1, $2 ::: $_\n";
	    }

	    #if ($string =~ /ProfilerMarker_SetSamplesAverageCount to\:\s*(\d*)\s+read back\:\s*(\d*)/) {
	    if ($string =~ /_SetSamplesAverageCount to\:\s*(\d*)\s+read back\:\s*(\d*)/) {
		$num_averages = $2;
		# print "henk num averages: $num_averages,s $1, $2 ::: $_\n";
	    }

	    if ($string =~ /UTL\:\:UTL_VI\:\:ClearMeasurements/) { # im filtering this API out as it is called within VI::MeasureIAverage
		next;
	    }

		if ($string =~ /UTL\:\:UTL_(VI\:\:\w+)/) {
			# index($string, "UTL::UTL_VI::Wait");     # Returns -1 (not found)
			if (index($string, "UTL::UTL_VI::Wait") == -1 ) {
				$utl_method_name = $1;
				$utl_method_name_prev = $utl_method_name;
				$stack_level_prev = $stack_level;
				$time_type = "DriverTime";

				$record = 1;
			}
			else {
				if ($stack_level eq $stack_level_prev) {
					$time_type = "QueuedTime";
					#printf (" %d UTL Wait Method:           %s, prev: %s\n", $source_line_counter, $1, $utl_method_name_prev);
					$utl_method_name = $utl_method_name_prev;
					$record = 1;
				}
				else {
					$record = 0;
				}
			}
	    }
	    elsif ($string =~ /UTL\:\:UTL_(TIME\:\:WaitForAllDelays+)/) {
		if ($stack_level eq $stack_level_prev) {
		    $time_type = "QueuedTime";
		    #printf (" %d UTL Wait Method:           %s, prev: %s\n", $source_line_counter, $1, $utl_method_name_prev);
		    $utl_method_name = $utl_method_name_prev;
		    $record = 1;
		}
		else {
		    $record = 0;
		}
	    }
	    else {
		$record = 0;
	    }

	    if (0) {
		printf ("debug: %d, %.2f,%.2f,%.2f,%d,%s, num_ch: %d, ch_type: %s, samples: $num_samples, ave: $num_averages, rec: %d, stack_prev: %d, meth: $utl_method_name, utl_method_name_prev: %s\n", 
			$source_line_counter, $start_time, $stop_time, $delta_time, $stack_level, $string, $num_channels, $channel_type, $record, $stack_level_prev, $utl_method_name_prev);
	    }

	    my $log_num_samples = -1;
	    my $log_num_averages = -1;
	    if (($utl_method_name eq "VI\:\:MeasureVAverage") || ($utl_method_name eq "VI\:\:MeasureIAverage")) {
		$log_num_samples = $num_samples;
		$log_num_averages = $num_averages;
		#print ("** eq *** henk $log_num_samples, $log_num_averages, $utl_method_name\n");
	    }
	    else {
		#print ("** ne ************ henk $log_num_samples, $log_num_averages $utl_method_name\n");
	    }

            if ($record == 1) {
		if (defined $values{$en_sys_dly}{$channel_type}{$num_channels}{$cpp_method_name}{$utl_method_name}{$log_num_samples}{$log_num_averages}{$time_type}{"min"}) {
		    if ($delta_time < $values{$en_sys_dly}{$channel_type}{$num_channels}{$cpp_method_name}{$utl_method_name}{$log_num_samples}{$log_num_averages}{$time_type}{"min"}) {
			$values{$en_sys_dly}{$channel_type}{$num_channels}{$cpp_method_name}{$utl_method_name}{$log_num_samples}{$log_num_averages}{$time_type}{"min"} = $delta_time;
		    }
		}
		else {
		    $values{$en_sys_dly}{$channel_type}{$num_channels}{$cpp_method_name}{$utl_method_name}{$log_num_samples}{$log_num_averages}{$time_type}{"min"} = $delta_time;
		}
		
		if (defined $values{$en_sys_dly}{$channel_type}{$num_channels}{$cpp_method_name}{$utl_method_name}{$log_num_samples}{$log_num_averages}{$time_type}{"max"}) {
		    if ($delta_time > $values{$en_sys_dly}{$channel_type}{$num_channels}{$cpp_method_name}{$utl_method_name}{$log_num_samples}{$log_num_averages}{$time_type}{"max"}) {
			$values{$en_sys_dly}{$channel_type}{$num_channels}{$cpp_method_name}{$utl_method_name}{$log_num_samples}{$log_num_averages}{$time_type}{"max"} = $delta_time;
		    }
		}
		else {
		    $values{$en_sys_dly}{$channel_type}{$num_channels}{$cpp_method_name}{$utl_method_name}{$log_num_samples}{$log_num_averages}{$time_type}{"max"} = $delta_time;
		}
		
		$values{$en_sys_dly}{$channel_type}{$num_channels}{$cpp_method_name}{$utl_method_name}{$log_num_samples}{$log_num_averages}{$time_type}{"counter"} += 1;
		$values{$en_sys_dly}{$channel_type}{$num_channels}{$cpp_method_name}{$utl_method_name}{$log_num_samples}{$log_num_averages}{$time_type}{"total_time"} += $delta_time;
	    }

	}
	$source_line_counter++;
    }


    my $excel_line_counter = 2;
    printf ("SysDly, ChType, NumCh, UserCPP, UTLMethod, NumSamples, NumAverages, NumCalls, MinTime, MaxTime, AveTime, TotalTime, Q-NumCalls, Q-MinTime, Q-MaxTime, Q-AveTime, Q-TotalTime\n");
    foreach my $dly(keys %values) {
	foreach my $ch_type(keys $values{$dly}) {
	    foreach my $num_ch(keys $values{$dly}{$ch_type}) {
		foreach my $cpp_meth(keys $values{$dly}{$ch_type}{$num_ch}) {
		    foreach my $utl_meth(keys $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}) {
			foreach my $num_samp(keys $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}) {
			    foreach my $num_ave(keys $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}) {

				if (defined $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"DriverTime"}) {
				    my $ave_time = 0.0;
				    if ($values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"DriverTime"}{"counter"} > 0) {
					$ave_time = $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"DriverTime"}{"total_time"} / $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"DriverTime"}{"counter"};
				    }
				    printf ("$dly, $ch_type, $num_ch, $cpp_meth, $utl_meth, $num_samp, $num_ave, %d, %.3f, %.3f, %.3f, %.3f",
					    $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"DriverTime"}{"counter"},
					    $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"DriverTime"}{"min"},
					    $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"DriverTime"}{"max"},
					    $ave_time,
					    $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"DriverTime"}{"total_time"});

				    if (defined $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"QueuedTime"}) {
					my $ave_time = 0.0;
					if ($values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"QueuedTime"}{"counter"} > 0) {
					    $ave_time = $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"QueuedTime"}{"total_time"} / $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"QueuedTime"}{"counter"};
					}
					printf (", %d, %.3f, %.3f, %.3f, %.3f",
						$values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"QueuedTime"}{"counter"},
						$values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"QueuedTime"}{"min"},
						$values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"QueuedTime"}{"max"},
						$ave_time,
						$values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{"QueuedTime"}{"total_time"});
				    }
				    else {
					#printf (", 0, 0.0, 0.0, 0.0, 0.0"),
				    }
#				    if ($utl_meth eq "VI::Connect")     { print ", 0.123, 0.456"; }  # printed in columns 'R' (driver time) and 'S' (queued time)
#				    elsif ($utl_meth eq "VI::ForceV")      { print ", 1.123, 2.456"; }
#				    elsif ($utl_meth eq "VI::Force")       { print ", 2.123, 3.456"; }
#				    elsif ($utl_meth eq "VI::Disconnect")  { print ", 5.123, 6.456"; }
#				    elsif ($utl_meth eq "VI::Gate")        { print ", 115.123, 226.456"; }

#				    print ",=K$excel_line_counter-R$excel_line_counter,=(K$excel_line_counter-R$excel_line_counter)/K$excel_line_counter"; # ideal hw driver value in column T and U
#				    print ",=Q$excel_line_counter-S$excel_line_counter,=(Q$excel_line_counter-S$excel_line_counter)/Q$excel_line_counter"; # ideal hw queued value in column V and X

				    $excel_line_counter++;
				    print "\n";
				}
			    }
			}
		    }
		}
	    }
	}
    }


    if (0) {
	printf ("SysDly, ChType, NumCh, UserCPP, UTLMethod, TimeType, NumSamples, NumAverages, NumCalls, MinTime, MaxTime, AveTime, TotalTime\n");
	foreach my $dly(keys %values) {
	    foreach my $ch_type(keys $values{$dly}) {
		foreach my $num_ch(keys $values{$dly}{$ch_type}) {
		    foreach my $cpp_meth(keys $values{$dly}{$ch_type}{$num_ch}) {
			foreach my $utl_meth(keys $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}) {
			    foreach my $num_samp(keys $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}) {
				foreach my $num_ave(keys $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}) {
				    foreach my $timeT (keys $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}) {
					#printf ("$ch_type, $num_ch, $cpp_meth, $utl_meth, $timeT, \n");
			
					my $ave_time = $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{$timeT}{"total_time"} / $values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{$timeT}{"counter"};
					printf ("$dly, $ch_type, $num_ch, $cpp_meth, $utl_meth, $num_samp, $num_ave, $timeT, %d, %.3f, %.3f, %.3f, %.3f\n",
						$values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{$timeT}{"counter"},
						$values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{$timeT}{"min"},
						$values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{$timeT}{"max"},
						$ave_time,
						$values{$dly}{$ch_type}{$num_ch}{$cpp_meth}{$utl_meth}{$num_samp}{$num_ave}{$timeT}{"total_time"});
				    }
				}
			    }
			}
		    }
		}
	    }
	}
    }
}


sub print_usage {
    print ("Usage:   parse_total_nest_csv.pl -<option> file_name.csv\n\n");
    print ("  Options:   -ramps      # extract detailed thresh hold ramp information\n");
    print ("             -force_v    # extract the native unision calls to force_v along with instrument information\n");
    print ("             -pmic_lib   # report the overhead of the pmic library per test\n");
    print ("             -by_instr   # report VI api calls by instrument-type\n");
    print ("             -vi_perf_tc # parse output for the VIPerfTestCase\n");
    print ("\n");
    exit;
}

# Main program
if ($number_args != 2) {
    print_usage();
}

$file_name = $ARGV[1];

if ($ARGV[0] eq "-ramps") {
    parse_ramps();
}
elsif ($ARGV[0] eq "-force_v") {
    force_v();
}
elsif ($ARGV[0] eq "-pmic_lib") {
    pmic_lib();
}
elsif ($ARGV[0] eq "-by_instr") {
    by_instr();
}
elsif ($ARGV[0] eq "-by_tmp") {
    by_tmp();
}
elsif ($ARGV[0] eq "-vi_perf_tc") {
    by_vi_perf_tc();
}
else {
    print_usage();
}
