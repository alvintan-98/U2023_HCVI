#!/usr/bin/perl
#
#******************************************************************************
#
#   File name : HSXOR_Translator.pl
#   Purpose   : To convert enVision pattern files to HSXOR capability.
#   History   :
#               "R1.2";  # 020926 rl  Original coding and minor mods.
#               "R1.2i"; # 021205 wmk Renamed from "hxorpt" to "HSXOR_Translator.pl", general cleanup.
#               "R1.3";  # 021210 wmk Fixed Path(name) issue with ExternalRefs. 
$version =      "R1.3i"; # 021212 wmk ...
#
#
#   Limitations:
#       o
#       o
#
#*******************************************************************************
#   
#   ToDo
#   What was Ron trying to do for R1.3?
#   Takes way... too long to create HSXOR pattern.
#   Cleanup in parsing ExternalRefs - skipped Ron's code, remove.
#   Cleanup parsing of AdapterBoard
#   
#   
#   
#   
#   
#   
#   
#   
#   
#   

require "ctime.pl";

$cmd_path = $0;
$cmd_path !~ s,/[^/]*$,, && ($cmd_path = '.');                  # extract the path of the HSXOR_Translator.pl Perl script
push(@INC, join('', $_, $cmd_path));                            # add this path to look for 'require'd' Perl files

$evoexists = 0;
$no_evo    = 0;
$user_specified_pattern_file = 'no';
my $i      = 0;
my $j      = 0;
$arg_count = 0;
$process_status = 'off';
open(ERROR_FILE, ">XOR_error_log");
$now = `date`;
printf ERROR_FILE "HSXOR Translation : $version, $now\n";
print "\nHSXOR Translator, Version $version\n";

$cmd_opt{'verbose'} = 0;
$cmd_opt{'trace'}   = 0;

foreach (@ARGV) {
    $argument[$arg_count] = $_;
    $arg_count++;	
}
&parse_CommandLine;

if ($cmd_opt{'evaSource'}) {
    print "-e eva_filename      = $cmd_opt{'evaSource'}\n";
} else {
    die "!! Invocation Error: -e eva_filename argument missing.\n";
}
if ($cmd_opt{'PatternToTranslate'}) {
    print "-p pattern_filename  = $cmd_opt{'PatternToTranslate'}\n";
} else {
    die "!! Invocation Error: -p pattern_filename argument missing.\n";
}
if ($cmd_opt{'HSXOR_PinList'}) {
    print "-t HSXOR_PinList     = $cmd_opt{'HSXOR_PinList'}\n";
} else {
    die "!! Invocation Error: -t HSXOR_PinList argument missing.\n";
}
print "\n";

if ($arg_count > 0) {
    open(EVA_FILE, "<$evafilename") || die "Can't open eva file $evafilename\n";

    push(@enVisionFiles, "$evafilename");                       # add main .eva file to enVisionFiles array
    &parse_ExternalRefs;

    # 
    print "Searching $evafilename for AdapterBoard and alias character information\n" if -r $evafilename;
    if ($process_status_eva eq 'eva') {
	&search_for_pin_channels;
    }
    
    # Parse pattern for SignalHeader
    $evoexists = 1 if -r $patternfilename;
    if ($evoexists == 1) { 
        if ($cmd_opt{'verbose'}) {
            print "\nSearching $patternfilename for SignalHeader name\n" if -r $patternfilename;
        }
        open(EVO, "<$patternfilename") ||die "Can't open pattern file $patternfilename. Check file rights.\n";
        $process_status = 'pattern';
	&search_SignalHeader;
    }
	    
    if (($user_specified_pattern_file = 'yes') and ($evoexists == 0)) {
        print "Can't open user specified pattern $patternfilename: Check path and file name\n";
    }

    # 
    if ($process_status_eva eq 'eva') {
	print "\nSearching files to match pattern SignalHeader $signalheaderfilename to AdapterBoard $adaptername\n" if ($cmd_opt{'verbose'});
	&create_pin_match_file;
	&match_pin_channels;
    }
    
    # Parse HSXOR Pin File
    open(LOG_FILE, ">xor_pin_log") if ($trace eq 'on');
    if ($tl_file_found eq 'yes') {
        if ($cmd_opt{'verbose'}) {
            print "\nReading HSXOR pin list in file $translation_pin_filename\n\tto SignalHeader $signalheaderfilename for HSXOR pin channel compatibility\n" if -r $translation_pin_filename;
        }
	open(TP_LIST, "<$translation_pin_filename");
    } else {
	printf ERROR_FILE "!Fatal error: Translation must include list of pins to translate. $translation_pin_filename not FOUND\n";
	print "\n!Fatal error Translation must include List of pins to translate $translation_pin_filename Not FOUND\n";
	die "Program terminated\n";
    }
#+++++++++++++++++++++++++++++++++++++++++++++++++
# match SignalHeader and AdapterBoard objects - 
# Create odd even pin map 
# check for translation capability and adjacent pin prouping
#+++++++++++++++++++++++++++++++++++++++++++++++++
    if ($process_status_tlist  eq 'translate_pin') {
	&match_translation_pins;
	close(LOG_FILE) if ($trace eq 'on');
    }
    
################# parse arguments to see if dummy alias file exists #########################
#
#############################################################################################
    for ($j = 0; $j <= ($arg_count-1); $j++) {
	if ($argument[$j] =~ /-a/) {                         #argument call -a => dummy alias file  out for 
	    $process_alias = 'dummy_alias'; 
	    
	    $dummy_alias_filename = $argument[$j+1];
	    $dummy_alias_exists = 'yes' if -e $dummy_alias_filename;
	    if ($cmd_opt{'verbose'}) {
		print "Found dummy alias file $dummy_alias_filename : Will skip database search for alias characters\n" if -r $dummy_alias_filename;
	    }
	    printf ERROR_FILE "dummy alias file $dummy_alias_filename doesn't exist\n" if ($dummy_file_exists ne 'yes');
	    open(ALIAS_DUMMY, "<$dummy_alias_filename") || die "Can't open file $dummy_alias_filename\n";
	}
    }
    
    if ($process_alias ne 'dummy_alias') {
	if ($process_status = 'pattern') {
	    $wft = &find_waveform_table;
	    
	    if (defined($wft)) {
		$wft_name = &find_Zipper;
		if (($process_status_eva eq 'eva') and (defined($wft_name))) {
		    $parse_default_wfg = &create_alias_list;
		    print "Alias List Status = $parse_default_wfg\n" if ($cmd_opt{'verbose'});
		}
	    } else {
		print "No WaveformTable information found in \"$patternfilename\" - Need to search for PatternGroup WaveformTable\n";
		if ($process_status_eva eq 'eva') {
		    $wft = &find_default_waveform;
		    if (defined($wft)) {
			$wft_name = $wft;
			$parse_default_wfg = &create_alias_list;
		    }  
		}
	    }
	}
	
	if ($parse_default_wfg == 1) {
	    print "Alias list created\n";
	    $first_pass_translation_enabled = 'yes';
	} else {
	    if ($use_dummy_alias ne 'yes') {
		print "!!Warning Not enough information to run translator - No alias characters found in Program $evafilename Database\n";
		print "Use -a option to operate on dummy alias list (Not enabled yet)\n";
		printf ERROR_FILE  "!!Warning Not enough information to run translator - No alias characters found in Program $evafilename Database\n";
		printf ERROR_FILE "Use -a option to operate on dummy alias list (Not enabled yet)\n";
	    }
	}
    }      
    if (($use_dummy_alias eq 'yes') and ($parse_default_wfg == -1)) {
	print "Dummy alias list not enabled yet\n";
    }

    # Execute Pass(1)
    if (($first_pass_translation_enabled eq 'yes') and ($process_status eq 'pattern')) {
	print "\nStarting first pass of HSXOR Translation on enVision file \"$patternfilename\"\n";
	print "Pre-processing to expand repeats and create alias strings for HSXOR waveforms\n" if ($cmd_opt{'verbose'});
	$pass_two_start = &Pass1_HSXOR;
    }
    
    # Execute Pass(2)
    if ($pass_two_start == 1) {
	$now= `date`;
	print "\nStarting Pass(2) on Vector Image file at $now\n";
	&Pass2_HSXOR;
    }
    close(ERROR_FILE);
    $now = `date`;
    print "HSXOR Pattern Translation complete at $now\n";

###################### Create HSXOR _Waveform Data base for input to create Overlay file #####################   
    if ($cmd_opt{'MakeWFT'}) {
        print "\nGenerating Waveform Overlay Object HSXOR_$wft_name\n";

        if ($patternfilename =~ /(.+)\/(.+)$/) {
            $PathName = $1;
            $FileName = $2;
        } else {
            $FileName = $patternfilename;
        }

        $FileName =~ /(.+)\.evo/ && ( $xor_wfm_db_name = 'HSXOR_wfm_data_base_' . $1);
        $xor_timing_name = "HSXOR_timing_" . $1 .".evo";

        #if ($patternfilename =~ /.evo/) {
        #    $_ = $patternfilename;
        #    s/.evo//;
        #    $patternfilename = $_;
        #}
        
        #$xor_wfm_db_name = 'XOR_wfm_data_base_'.$patternfilename;

        

        print "\nCreating Waveform Data base file $xor_wfm_db_name\n";
        open(WFM_DB, ">$xor_wfm_db_name");
        printf WFM_DB "$build_revision\n";
        printf WFM_DB "!wft $wft_name $patternfilename\n";

        while (($key,$value) = each %pinlist) {
            printf WFM_DB "pin list hash $key => $value\n";
            $pair_it = $pinlistpair{$key};
            printf WFM_DB "pin list pair $pair_it\n";
            $data_seq_it = $data_seq{$key};
            printf WFM_DB "data seq hash      => $data_seq_it\n";
        }
        printf WFM_DB "^Strobe Sequences\n";  

        while (($key,$value) = each %stb_pinlist) {
            printf WFM_DB "strobe pin list hash $key => $value\n";
            $pair_it = $stb_pinlistpair{$key};
            printf WFM_DB "strobe pin list pair $pair_it\n";
            $data_seq_it = $stb_data_seq{$key};
            printf WFM_DB "strobe data seq hash      => $data_seq_it\n";
        }
        close(WFM_DB);

        exec "$cmd_path/wf_create", "-w", "$xor_wfm_db_name", "-o", "$xor_timing_name";
    }
} # end of main program


# -------------------------------------------------------------------------
sub parse_CommandLine {
# Command line processing                               !!! needs some work !!!
    if ($#ARGV == -1) { &Usage; }

    for ($j = 0; $j <= ($arg_count-1); $j++) {
	if ($argument[$j] =~ /-e/) {
            $evafilename = $argument[$j+1];
            if ($evafilename !~ /.eva\b/) { $evafilename = $evafilename . '.eva'; }
            $cmd_opt{'evaSource'} = $evafilename;
            $process_status_eva = 'eva';                        # leave this flag for now, used in further decisions
        }
        if ($argument[$j] =~ /-p/) {
            $patternfilename = $argument[$j+1];
	    if ($patternfilename !~ /.evo\b/) {
		$trunc_evo = $patternfilename;
		$patternfilename = $patternfilename . '.evo';
            }
            $cmd_opt{'PatternToTranslate'} = $patternfilename;
            $user_specified_pattern_file = 'yes';
        }
        if ($argument[$j] =~ /-t\b/) {
            $translation_pin_filename = $argument[$j+1];
            $cmd_opt{'HSXOR_PinList'} = $translation_pin_filename;
            $process_status_tlist = 'translate_pin';
            $tl_file_found = 'yes' if -e $translation_pin_filename;
        }
        if ($argument[$j] =~ /-v/) {
            $cmd_opt{'verbose'} = 1;
        }
        if ($argument[$j] =~ /-tr/) {
            $cmd_opt{'trace'} = 1;
            $trace = 'on';
        }
        if ($argument[$j] =~ /-wf/) {
            $cmd_opt{'MakeWFT'} = 1;
        }
    }
    print "Trace = $trace\n" if ($trace eq 'on');

}

# -------------------------------------------------------------------------
sub Usage {
    print "Usage : HSXOR_Translator.pl .......  \n";
    print "\nCommand line options for HSXOR Translations :\n";
    print "\t-e eva_filename        : (required) (path optional)\t Required name of the main eva file that the pattern translation source is attached to.\n";
    print "\t-p pattern_filename    : (required)    Single cycle .evo pattern that is the source file for the HSXOR translation.\n";
    print "\t-t HSXOR_PinList       : (required)    List of pins in the source pattern SignalHeader that are to be\n";
    print "\t                                       converted to HSXOR operating mode.\n"; 
    print "\t-wf                    : (recommended) Create a waveform object to operate pattern in HSXOR mode.\n";
    print "\t-o output_filename     : (optional)    User specified .evo filename for HSXOR pattern conversion. If\n";
    print "\t                                       omitted, the output pattern file name defaults to HSXOR_(filename),\n";
    print "\t                                       where filename is the specified pattern input.\n"; 
    print "\t-v                     : Verbose mode  Print out status to command line.\n";
    print "\t-tr                    : Trace mode    If enabled, trace files are created in user directory to debug\n";
    print "\t                                       translation sequences.\n";
}

# -------------------------------------------------------------------------
sub parse_ExternalRefs {
    # process EVA FILE
    $/ = "__!!__";
    $* = 1;
    $enVision_file = <EVA_FILE>;

#ExternalRef {
#    File = "device.evo";
#}
#ExternalRef {
#    File = "TIexterns.evo";
#    Path = "/net/viper2/kordes/more_customers/ti/ComTestII/stdprogram";
#}
#ExternalRef {
#   Type = Pattern;
#   Cache = SLK2504_MDIO_REG25;
#   CachePath = "./Evos/$TESTER";   Path = "./Evos";
#   File = "SLK2504_MDIO_REG25.evo";
#   ObjectInfo = "AC_MDIO_10MHz_PatGrp";
#}

    while ($enVision_file =~ s/ExternalRef\s*\{([^\}]+)\}//) {
        $ExtRefData = $1;

        $ExtRefData =~ /Type\s*=\s*Pattern\s*;/ && next;        # skip pattern type .evo files

        $Path = "./";                                           # set default Path
        $ExtRefData =~ /File\s*=\s*\"([\w\.\$]+)\"\s*;/         && ($File = $1);
        $ExtRefData =~ /\bPath\s*=\s*\"([\w\.\$\/\\\~]+)\"\s*;/ && ($Path = $1);
        $Path =~ s/\/$//;

        #d print "$Path/$File\n";
        push(@enVisionFiles, "$Path/$File");
    }

    # While parsing .eva file, find active AdapterBoard
    $enVision_file =~ /TestProg\s*\w+\s*\{([^\}]+)\}/ && do {
        $TestProgData = $1;
        $TestProgData =~ /AdapterBoard\s*=\s*(\w+)\s*;/ && ($ActiveAdapterBoard = $1);
    };
    
    $/ = "\n";
    $* = 0;
}

# -------------------------------------------------------------------------
##########################################################
# Search and store Pin Channel numbers from AdapterBoard 
#
##########################################################
sub search_for_pin_channels {
    open(LOG_FILE, ">pin_out") if ($trace eq 'on');

    # initialize variables
    $process_pin_info   = 'off';
    $found_adapterboard = 0;
    $process_ext_ref    = 'off';
    $num_of_adapter_objects = 0;
    $l = 0;
    $k = 0;
    $a = 0;

    goto SkipRonsStuff;
    
    # process EVA FILE
    while (<EVA_FILE>) {
	$l++;
	$k = 1;
	if ($_ =~ /enVision:/) {
	    print "build revision = $_\n" if ($cmd_opt{'verbose'});
	    $build_revision = $_;
	    chomp($build_revision);
	}
	@adapter_board = split;
   
        # Search for AdapterBoard declaration

	foreach(@adapter_board){
	    if (($_ =~ /\bAdapterBoard/) or ($process_pin_info eq 'on')) { # build Adapter Array to map Pin Name and Pin Number
                $process_pin_info = 'on';
                $found_adapterboard = 1;
                $AdapterWordTotal++;
                $pin_info[$AdapterWordTotal] = $_;

                if (($AdapterWordTotal == 3) and ($pin_info[$AdapterWordTotal] !~ /[\{]/)) {
                    $process_pin_info   = 'off';
                    $found_adapterboard = 0;
                    $AdapterWordTotal   = 0;			    
                }
			
                if (($pin_info[$AdapterWordTotal] =~ /[\}]/) and ($pin_info[$AdapterWordTotal-1] =~ /[\}]/) and ($pin_info[$AdapterWordTotal-2] =~ /[\}]/) ) {
                    $num_of_adapter_objects++;
                    $process_pin_info = 'off';
                    $length_adapter_object[$num_of_adapter_objects] = $AdapterWordTotal;
                    $AdapterWordTotal = 0;
                }	
            }

	    # process External Reference files
	    if (($_ =~ /\bExternalRef/) or ($process_ext_ref eq 'on')) {
		$process_ext_ref = 'on';
		$ext_ref_total++;
		$ext_ref_info[$ext_ref_total] = $_;

		if ($_ =~ /[\}]/) {
		    $process_ext_ref = 'off';
		}
	    }
	}
    }
    
    # Create External reference arrays External References

    $number_of_path_names = 0;
    $number_of_file_names = 0;
    # print "AdapterBoard found = $found_adapterboard\n";
    open(EXT_REF_INFO, ">ext_ref_info_log");
    if ($found_adapterboard == 0) {
	foreach(@ext_ref_info) {  # process external reference files

            $n++; #word counter
            printf EXT_REF_INFO "$n $_\n";

            if ($_ =~ /\bPath\b/) {
                print "Pathname = $ext_ref_info[$n+1]\n" if ($cmd_opt{'verbose'});     
                $number_of_path_names++;
                $_ = $ext_ref_info[$n+1];
                s/\"//g;
                s/;//;
                $path[$number_of_path_names] = $_;
		
            }
            if ($_ =~ /File/) {
                $number_of_file_names++;
                $_ = $ext_ref_info[$n+1];
                s/\"//g;
                s/;//;
                $file[$number_of_file_names] = $_;		
            }
	}
    }


    # Create path names and file names for external ref searches
    foreach (1..$number_of_path_names) {
	$path[$_] =~ /(.)$/;
	if ($1 ne "/") {
            $path[$_] = $path[$_]."/";
        }

	$enVisionFiles[$_]      = $path[$_].$file[$_];
	$temppath[$_]      = $enVisionFiles[$_];
	$temppathcyc[$_]   = $enVisionFiles[$_];
    }

  SkipRonsStuff:
    
    print "\n";
    foreach $nthFile (@enVisionFiles) {
        if ($nthFile =~ /./) {
            $file_handle_name = $nthFile;
            $found_file = open(EXT_FILE, "<$file_handle_name") or print "Can't open ExternalRef'd file : $file_handle_name\n";
            if ($found_file) {
                print "\tSearching file $nthFile for AdapterBoard object\n" if ($cmd_opt{'verbose'});
		while (<EXT_FILE>) {
		    $l++;
		    $k = 1;
		    @adapter_board = split;
   
#Search for AdapterBoard tag

		    foreach (@adapter_board){
	    
			if (($_ =~ /\bAdapterBoard/) or ($process_pin_info eq 'on')) { #build Adapter Array to map Pin Name and Pin Number

                            $process_pin_info   = 'on';
                            $found_adapterboard = 1;
                            $AdapterWordTotal++;
                            s/;//;
                            $pin_info[$AdapterWordTotal] = $_;
                            if ($AdapterWordTotal == 2) { $adaptername = $pin_info[2]; }
                            if (($AdapterWordTotal == 3) and ($pin_info[$AdapterWordTotal] !~ /[\{]/)) {
                                $process_pin_info   = 'off';
                                $found_adapterboard = 0;
                                $AdapterWordTotal   = 0;			    
			    
                            }
			
                            if (($pin_info[$AdapterWordTotal] =~ /[\}]/) and ($pin_info[$AdapterWordTotal-1] =~ /[\}]/) and ($pin_info[$AdapterWordTotal-2] =~ /[\}]/)) {
                                $num_of_adapter_objects++;

                                $process_pin_info = 'off';
                                $length_adapter_object[$num_of_adapter_objects] = $AdapterWordTotal;

                                $AdapterWordTotal = 0;
			    
                                print "\n>>> Found AdapterBoard object \"$adaptername\" in $file_handle_name\n\n" if ($cmd_opt{'verbose'});
                            }	
                        }
                        #process External Reference files
                        if (($_ =~ /\bExternalRef/) or ($process_ext_ref eq 'on')) {
                            $process_ext_ref = 'on';
                            $ext_ref_total++;
                            $ext_ref_info[$ext_ref_total] = $_;

                            if ($_ =~ /[\}]/) {
                                $process_ext_ref = 'off';
                            }
                        }
                    } # end of foreach (@adapter_board) ...
                } # end of while (<EXT_FILE>) ...
                close(EXT_FILE);
            }
        }
    }	


    # Map Pin Numbers and Pin Names from AdapterBoard create data file for main program check
    for ($a = 1; $a <= $num_of_adapter_objects; $a++) {
        foreach (0..$length_adapter_object[$a]) {
            if ($pin_info[$_] =~ /Name/) {
                print LOG_FILE "$pin_info[$_+2] $pin_info[$_+19]\n" if ($trace eq 'on');
                $adapter_hash{$pin_info[$_+2]} = $pin_info[$_+19]; #create hash for SignalHeader comparison
            }
        }
    }
    printf OUT_FILE "\n";

    close(EVA_FILE);
    close(OUT_FILE);
}

# -------------------------------------------------------------------------
###############################################################
#Search and find SignalHeader file listed in pattern .evo ####
#
###############################################################
sub search_SignalHeader {
    $process_pin_info  = 'off';
    $signalheaderfound = 'no';
    $l = 0;
    $k = 0;
    $a = 0;   
    $stopwhileloop     = 0;
    $signalheadertotal = 0;
    $vectorsearchsh    = 'yes';

#check  Evo file

    while (<EVO>) {
	@signalheader = split;

	foreach (@signalheader) {
	    if (($_ =~ /SignalHeader/) or ($signalheaderfound == 'yes')) {
		$signalheadertotal++;
		$signalheaderfound = 'yes';
		$signalheaderarray[$signalheadertotal] = $_;
		if (($_ =~ /;/) and ($signalheaderarray[$signalheadertotal-1] =~ /SignalHeader/)) {
		    s/;//;
		    $signalheaderfilename = $_;
		    $stopwhileloop = 1;
		    print ">>> SignalHeader object name = $signalheaderfilename\n";
		}
	    }
	
            # search for SignalHeader in vector lines
            if ($signalheaderfound == 'no') {
                if (($_ =~ /\*/) or ($vectorsearchsh = 'yes')) {
                    $vectorshtotal++;
                    $vectorsearchsh = 'yes';
                    $vectorsharray[$vectorshtotal] = $_;
                    if (($_ =~ /;$/) and ($vectorsharray[$vectorshtotal-1] !~ /;/) and ($vectorsharray[$vectorshtotal-2] =~ /\*$/)) {
                        s/;//;
                        $signalheaderfilename = $_;
                        $stopwhileloop = 1;
                        print "Vector SignalHeader $signalheaderfilename\n";
                    }
                }
            } 

	}
	if ($stopwhileloop == 1) { last; }
    }
    
    if (($signalheaderfound eq 'no') and ($vectorsearchsh eq 'no')) {
	die "No SignalHeader information found in pattern:$patternfilename \n Please modify pattern to include SignalHeader reference\n" ;
    }
}

# -------------------------------------------------------------------------
###### search .eva and ExternalRefs for SignalHeader name
#Create a hash and file structure to match against AdapterBoard file
#
############################################################
sub create_pin_match_file {
    open(LOG_FILE, ">signal_header.log") if ($cmd_opt{'trace'});

    print "\nSearching for SignalHeader $signalheaderfilename in enVision files\n\n" if ($cmd_opt{'verbose'});
    $signal_header_total   = 0;
    $process_signal_header = 0;
    $found_signal_header   - 0;
    
    foreach $nthFile (@enVisionFiles) {
        if (($nthFile =~ /./) && ($found_signal_header == 0)) {
            open(ENV_FILE, "<$nthFile") || die "Can't open enVision file : \"$nthFile\"\n";
            print "\tSearching for SignalHeader $signalheaderfilename in \"$nthFile\"\n" if ($cmd_opt{'verbose'});

            while (<ENV_FILE>) {
                @signal_header_pins = split;
                foreach (@signal_header_pins) {	
                    if ((($_ =~ /\b$signalheaderfilename\b/) && ($_ !~ /;$/)) || ($process_signal_header == 1)){ #Screen out other SignalHeaders 
                        if ($cmd_opt{'verbose'}) {
                            print "\n>>> Found SignalHeader $signalheaderfilename in \"$nthFile\"\n\n" if ($process_signal_header == 0);
                        }
                        $process_signal_header = 1;
                        $signal_header_total++;
                        $signal_header_info[$signal_header_total] = $_;
                        if (($_ =~ /\{/) and ($signal_header_info[$signal_header_total-1] =~ /Signals/)) {
                            $log_signal_header   = 'yes';
                            $found_signal_header = 1;
                        }
                        if ($_ =~ /\}/) {
                            $process_signal_header = 0;
                            $log_signal_header     = 'no';
                        }
                        if (($log_signal_header eq 'yes') and ($_ !~ /\{/)) {
                            $total_signals_in_header++;
                            $signal_header_pin_name[$total_signals_in_header] = $_;
                            printf LOG_FILE "$_ $total_signals_in_header \n" if ($cmd_opt{'trace'});
                        }
                    }
                }
            }  # end of while (<ENV_FILE>) ... loop
            close(ENV_FILE);
        } 
    } # end of foreach $nthFile (@enVisionFiles)

    close(LOG_FILE) if ($cmd_opt{'trace'});
} # end of parse SignalHeader routine  

# -------------------------------------------------------------------------
sub match_pin_channels  {
    open(LOG_FILE, ">match_log") if ($trace eq 'on');
    $signal_count=0;
    while (($key, $value) = each %adapter_hash) {
#	printf LOG_FILE "$key=> $value\n" if ($trace eq 'on');
	foreach (@signal_header_pin_name) {
	    if (($_ =~ /\b$key\b/) and ($_ !~/;$/)) { 
                $total_signals++;
		printf LOG_FILE "$_ => $value\n" if ($trace eq 'on');
	    }
	}
    }

    foreach (@signal_header_file_name) {
	$signal_count++;
	$signal_name[$signal_count] = $_;
    }
    # print " Total signals matched in SignalHeader $signalheaderfilename = $total_signals\n"; 
    close(LOG_FILE) if ($trace eq 'on');
}

# -------------------------------------------------------------------------
######################################################################
#
#Parse Translation pin List file, Match differential pairs and create
#map for adding mux pins in new pattern and SignalHeader
#
#######################################################################
sub match_translation_pins {
    open(LOG_FILE, ">tl_log") if ($trace eq 'on');
    $process_tl_info = 'off';
    $odd_even        = 0;
    $tl_line_total   = 0;
    $adjacent        = 0;
    $i++;
    $signal_header_position = 0;
    $comment = 'off';

    while (<TP_LIST>) {
	if ($_ !~ /^\#/ ) { # filter out comments
	    @array_tl = split;
	    $tl_line_total++;
	    $process_tl_info = 'yes';
	}

	foreach (@array_tl) {
            if ($_ =~ /\#/) { $process_tl_info = 'no'; } # screen out comments
            if ($process_tl_info eq 'yes'){ 
                $tl_info_odd[$tl_line_total]  = $_ if ($odd_even % 2 == 1);
                $tl_info_even[$tl_line_total] = $_ if ($odd_even % 2 == 0);
                $odd_even++;  
                $pair{$tl_info_even[$tl_line_total]} = $tl_info_odd[$tl_line_total];
                $pair{$tl_info_odd[$tl_line_total]}  = $tl_info_even[$tl_line_total];
            }
        }
	printf LOG_FILE "$tl_line_total o $tl_info_odd[$tl_line_total] p $pair{$tl_info_odd[$tl_line_total]} e $tl_info_even[$tl_line_total] p $pair{$tl_info_even[$tl_line_total]}\n" if ($trace eq 'on');
    }

    printf LOG_FILE "Line total = $tl_line_total\n" if ($trace eq 'on');

########################
#   Error Check the pin pairs 
#   1) check to see if pins are adjacent 
#   2) check to see if odd and even channels in pin map are set to an odd and even channel
#   3) check to see if even channel < odd channel i.e 0,1 2, 3 etc...
#   4) If set warning messages	    
#################################


    if ($tl_line_total > 1) {
        foreach(1..$tl_line_total) {
            if ($trace eq 'on') {
#	printf LOG_FILE "$tl_info_even[$_] is paired with $tl_info_odd[$_]\n"  ;
#	printf LOG_FILE "$tl_info_even[$_] is on channel $adapter_hash{$tl_info_even[$_]}\n" ;
#	printf LOG_FILE "$tl_info_odd[$_] is on channel $adapter_hash{$tl_info_odd[$_]}\n";
            }
            if ($adapter_hash{$tl_info_even[$_]} % 2 == 1) { 
                printf ERROR_FILE "!Warning $tl_info_even[$_] is set to even in translation pinlist file $translation_pin_filename but \n";
                printf ERROR_FILE " is not on an even tester pin; Channel $adapter_hash{$tl_info_even[$_]} in AdapterBoard object $adaptername\n";
            }
            if ($adapter_hash{$tl_info_odd[$_]} % 2 == 0) { 
                printf ERROR_FILE "!Warning $tl_info_odd[$_] is set to odd in translation pinlist file $translation_pin_filename but \n";
                printf ERROR_FILE "is not on an odd tester pin; Channel $adapter_hash{$tl_info_odd[$_]} in AdapterBoard object $adaptername\n";
            }
            if (($adapter_hash{$tl_info_even[$_]} % 2 == 0) and ($adapter_hash{$tl_info_even[$_]} > $adapter_hash{$tl_info_odd[$_]})) {
                printf ERROR_FILE "!Warning --$tl_info_even[$_]\/$tl_info_odd[$_] on channels $adapter_hash{$tl_info_even[$_]}\/$adapter_hash{$tl_info_odd[$_]} crosses pin mux boundaries --HSXOR will not operate with this pin map\n";
            }
            if (($adapter_hash{$tl_info_odd[$_]} % 2 == 0) and ($adapter_hash{$tl_info_odd[$_]} > $adapter_hash{$tl_info_even[$_]})) {
                printf ERROR_FILE "!Warning --$tl_info_odd[$_]\/$tl_info_even[$_] on channels $adapter_hash{$tl_info_odd[$_]}\/$adapter_hash{$tl_info_even[$_]} crosses pin mux boundaries --HSXOR will not operate with this pin map\n";
            }
        }
    }
   
#++++++++++++++++++++++++++++++
# ERROR Check
# Check to see if channels are adjacent:  If channels are not adjacent kill script 
#
######################################################################

    foreach (@signal_header_pin_name) {
        $signal_header_position++ if ($_ =~ /./);
        if ($_ =~ /./) { $translation_pin_field[$signal_header_position] = $_; }
    }

    foreach (1..$signal_header_position) {
        $translation_bit{$translation_pin_field[$_]} = 0;   #Initialize pin field translation bit
        printf LOG_FILE "$_ $translation_pin_field[$_] $translation_bit{$translation_pin_field[$_]}\n" if ($trace eq 'on');
    }
    for ($j = 1; $j <= $signal_header_position; $j++) {
        # printf LOG_FILE "\(Signal name = $translation_pin_field[$j]\)\n" if ($trace eq 'on');
        foreach (@tl_info_even) {
            $xor_target = $_;
            # printf LOG_FILE "match target = $_ \n" if ($_=~/./);
            if ($_ =~ /./) {
                if ($translation_pin_field[$j] =~ /$xor_target/) { 
                    if ($trace eq 'on') {
                        printf LOG_FILE "even pin => $_\n" if ($_=~/./);
                    }
                    $translation_bit{$translation_pin_field[$j]} = 1;
                    printf LOG_FILE "XOR bit => $translation_pin_field[$j] = $translation_bit{$translation_pin_field[$j]}\n" if ($trace eq 'on');
                }
            }

            if (($translation_pin_field[$adjacent] =~ /$tl_info_even[$j]/) and ($translation_pin_field[$adjacent+1] !~ /$tl_info_odd[$j]/)) {
                printf ERROR_FILE "!Fatal Error, Translation pins called out $tl_info_even[$j]/$tl_info_odd[$j] must be listed in adjacent cells in SignalHeader File $signalheaderfilename\n";
                die "Translation Fatal Error!! Translation file $translation_pin_filename calls out $tl_info_even[$j]/$tl_info_odd[$j] that are NOT in adjacent pin fields in $signalheaderfilename\n";
            }
        }
    }

    while (($key, $value) = each %translation_bit) {
        printf LOG_FILE "pin $key xor bit $value\n" if ($trace eq 'on');
    }
    close(LOG_FILE) if ($trace eq 'on');
}

# -------------------------------------------------------------------------
sub find_waveform_table {
    $found_DefaultWFT = 0;
    open(LOG_FILE, ">wft.log") if ($cmd_opt{'trace'});
    if ($cmd_opt{'verbose'}) {
   	print "\nSearching \"$patternfilename\" for Default WaveformTable reference\n" if -r $patternfilename;
    }

    # Search pattern .evo for WFT
    if ($evoexists == 1) { 
	open(EVO, "<$patternfilename") || die "Can't open pattern file \"$patternfilename\". Check file rights.\n";
	while (<EVO>) {
	    if ($_ =~ /Default\s*WaveformTable\s(\w+)\s*;/) {
		# $temp =~ /(\w+) (\w+) (\w+)/;
                $DefaultWaveformTable = $1;
		$waveform_table_link = $DefaultWaveformTable;
		printf LOG_FILE "waveform table link = $waveform_table_link\n" if ($cmd_opt{'trace'});
		print "\nWaveformTable $waveform_table_link found in \"$patternfilename\".\n" if ($cmd_opt{'verbose'});
		print "This will be used to search zipper reference to find waveform definitions for HSXOR translation\n" if ($cmd_opt{'verbose'});
		$found_DefaultWFT = 1;
	    }
	    if ($found_DefaultWFT == 0){
		if (($_ =~ /\*/) and ($_ !~ /\"/)) {
		    @vector_array = split;
		    foreach (@vector_array){
			$vec_word_count++;
			s/;//;
			$wft_info[$vec_word_count] = $_;
		    }			 
		    if (($wft_info[1] =~ /\*$/) and (defined($wft_info[2]))) {
			$found_DefaultWFT = 1;
			$waveform_table_link = $wft_info[2];
		    }
		    $vec_word_count = 0;
		    printf LOG_FILE "waveform_table_link = $waveform_table_link\n" if ($cmd_opt{'trace'});
		}
	    }
	    last if ($found_DefaultWFT == 1);
	}
	
	if ($found_DefaultWFT == 0) {
	    print ERROR_FILE "! Warning - No WaveformTable information found in this pattern \"$patternfilename\"\n";
	    print ERROR_FILE "Must Search for Default WaveformTable information by pattern group\n";
	    print "! Warning - No WaveformTable information found in this pattern \"$patternfilename\"\n";
	    print "Must Search for Default WaveformTable information by pattern group\n";
	}
	close(EVO);
    }
    close(LOG_FILE) if ($cmd_opt{'trace'});
    return($waveform_table_link);
}

# -------------------------------------------------------------------------
###########################################
# Find Zipper Table Binding (if standard waveform group does not contain alias information)
#
###########################################
sub find_Zipper {
    open(LOG_FILE, ">zipper.log") if ($cmd_opt{'trace'});

    #foreach (@_) {
    #   $zip_count++;
    #   $zipper_ref[$zip_count] = $_;
    #   printf LOG_FILE "Zipper = $zipper_ref[$zip_count] $_\n" if ($trace eq 'on');
    #}
    print "\nZipper WFTRef => $wft\n" if ($cmd_opt{'verbose'});
    $found_zipper     = 0;
    $found_zipper_ref = 0;
    $wft_count        = 0;
    
    print "Searching for Zipper WFTRef $wft in enVision files\n\n" if ($cmd_opt{'verbose'});
    foreach $nthFile (@enVisionFiles) {
        if ($nthFile =~ /./) {
            open(ENV_FILE, "<$nthFile") || die "Can't open enVision file : \"$nthFile\"\n";
            print "\tSearching for Zipper WFTRef $wft in \"$nthFile\"\n" if ($cmd_opt{'verbose'});

            while (<ENV_FILE>) {
                if ($_ =~ /Zipper = Zipper/) {
                    chomp($_);
                    $found_zipper = 1;
                    printf LOG_FILE "$_ Found Zipper = $found_zipper Zipper_ref = $wft\n" if ($cmd_opt{'trace'});
                }
                if ($found_zipper == 1) {
                    if (($_ =~ /Row/) && ($_ =~ /$wft/)) {
                        @zip_array = split;
                        printf LOG_FILE "$_ $wft\n" if ($cmd_opt{'trace'});
                        print "\n>>> Found Zipper WFTRef $wft in \"$nthFile\"\n\n" if ($cmd_opt{'verbose'});			       
                        printf LOG_FILE "$_\n" if ($cmd_opt{'trace'});
		
                        foreach (@zip_array) {
                            $wft_count++;
                            $wft_info[$wft_count] = $_;
                            printf LOG_FILE "$wft_info[$wft_count] $wft_count\n" if ($cmd_opt{'trace'});
                            $wft_name = $_ if ($wft_info[$wft_count-2] =~ /=/);
                        }
                        $found_zipper_ref = 1;
                        printf LOG_FILE "WaveformTable name = $wft_name\n" if ($cmd_opt{'trace'});
                    }
                }
            }
            close(ENV_FILE);
        }
        #last if ($found_zipper == 1);
    } # end of foreach $nthFile (@enVisionFiles)

    if ($found_zipper_ref == 1) {
	print "Zipper WFTRef $zipper_ref[1] maps to WaveformTable => $wft_name\n" if ($cmd_opt{'verbose'});
    }

    close(LOG_FILE) if ($cmd_opt{'trace'});
    return($wft_name);
}

# -------------------------------------------------------------------------
############## Create Alias list ######################
# Using waveform file name search for alias characters used to determine we wil run 8 cycle or 4 cycle translation
#
#######################################################
sub create_alias_list {
    open(LOG_FILE, ">alias.log") if ($cmd_opt{'trace'});
    print "\nSearching for WaveformTable $wft_name in enVision files\n\n" if ($cmd_opt{'verbose'});
    $alias_count          = 0;
    $alias_info_total     = 0;
    $found_waveform_table = 0;
    $format               = 'don\'t care';
    $cell_count           = 0;
    $max_wf_count         = 0;

    foreach $nthFile (@enVisionFiles) {
        if ($nthFile  =~ /./) {
            open(ENV_FILE, "<$nthFile") || die  "Can't open enVision file : \"$nthFile\"\n";
            print "\tSearching for WaveformTable $wft_name in \"$nthFile\" to process alias characters and formats\n" if ($cmd_opt{'verbose'});

            $cell_count   = 0;
            $max_wf_count = 0;
            while (<ENV_FILE>) {
                if ($_ =~ /WaveformTable\s+$wft_name\s*\{/) {
                    printf LOG_FILE "$_\n" if ($cmd_opt{'trace'});
                    print "\n>>> Found WaveformTable $wft_name in file \"$nthFile\"\n\n" if ($cmd_opt{'verbose'});
                    $found_waveform_table = 1;
                }
                if ($found_waveform_table) {
                    $cell_count++ if ($_ =~ /\bCell\b/);
                    $found_alias  = 'no' if ($_ =~ /\bCell\b/);
                    $found_format = 'no' if ($_ =~ /\bCell\b/);
                    $compare_count = 0;
                    # printf LOG_FILE "$_\n" if ($cmd_opt{'trace'});
                    if (($_ =~ /\{/) and ($found_alias eq 'no')) {
                        @cell_array = split;
                        $found_alias = 'yes';
                        foreach(@cell_array) {
                            $count_info++;
                            $alias_info[$count_info] = $_;
                            $alias_char[$cell_count] = $alias_info[$count_info-2] if ($_ =~ /\{/);
                        }
                        printf LOG_FILE "Cell Count = $cell_count alias characters = $alias_char[$cell_count]\n" if ($cmd_opt{'trace'});
                    }
                    if ($found_format eq 'no') {
                        $format[$cell_count] = 'xcare';
                        $hashed_alias{$alias_char[$cell_count]} = $format[$cell_count];
                    }
                    if ((($_ =~ /DriveData/) and ($found_alias eq 'yes'))) {
                        @format_array = split;
                        foreach (@format_array) {
                            if ($_ =~ /DriveData/) {
                                $format[$cell_count] = 'NRZ';
                                $NRZ_set = 'on';
                            }
                            if (($_ =~ /DriveLow/) and ($NRZ_set eq 'on')) {
                                $format[$cell_count] = 'RZ';
                                $NRZ_set = 'off';
                            }
                            if (($_ =~ /DriveHigh/) and ($NRZ_set eq 'on')) {
                                $format[$cell_count] = 'RO';
                                $NRZ_set = 'off';
                            }				   
                        }
                        printf LOG_FILE "format = $format[$cell_count]\n" if ($cmd_opt{'trace'});
                        $found_format = 'yes';
                    }
                    if (($_ =~ /CompareData/) or ($_ =~ /CompareLow/) or ($_ =~ /CompareHigh/)) {
                        # printf LOG_FILE "$_\n" if ($cmd_opt{'trace'});
                        @stb_array = split;
                        $compare_count = 0;
                        foreach (@stb_array) {
                            if ($_ =~ /CompareData/) {
                                $compare_count++;
                                $format[$cell_count] = 'single_stb'  if ($compare_count == 1);
                                $format[$cell_count] = 'dbl_stbDD\\' if ($compare_count == 2);
                                $found_format = 'yes';
                            }
                            if ($_ =~ /CompareDataNot/) {
                                $compare_count++;
                                $format[$cell_count] = 'single_stb'  if ($compare_count == 1);
                                $format[$cell_count] = 'dbl_stbD\\D' if ($compare_count == 2);
                                $found_format = 'yes';
                            }
                            if ($_ =~ /CompareLow/) {
                                $compare_count++;
                                $format[$cell_count] = 'single_stb'  if ($compare_count == 1);
                                $format[$cell_count] = 'dbl_stbDd\\' if ($compare_count == 2);
                                $format[$cell_count] = 'dbl_stbdd\\' if ($compare_count == 2);
                                $found_format = 'yes';
                            }
                            if ($_ =~ /CompareHigh/) {
                                $compare_count++;
                                $format[$cell_count] ='single_stb'  if ($compare_count == 1);
                                $format[$cell_count] ='dbl_stbdD\\' if ($compare_count == 2);
                                $format[$cell_count] ='dbl_stbDD\\' if ($compare_count == 2);
                                $found_format = 'yes';
                            }
                        }
                        printf LOG_FILE "format = $format[$cell_count] $cell_count\n" if ($cmd_opt{'trace'});	
                    }
                } # end of if (($_ =~ /$wft_name/) and ($_ =~ /WaveformTable/)) ...
            } # end of while (<ENV_FILE>) ...
            close(ENV_FILE);
        } 
        last if ($found_waveform_table == 1);
    } # end of foreach $nthFile (@enVisionFiles)

    if ($cmd_opt{'verbose'}) {
	foreach(1..$cell_count) { 
	    print "Format = $_:$format[$_]\n";
	}
    }
    
########## Strip format cells of slash characters ##########
#  Scrub Formats to generate drives and strobes
############################################################
    foreach $n (1..$cell_count) {
	$cnt_alias++;
	if ($alias_char[$n] =~ /\//) { 
	    printf LOG_FILE "Slash Cell = $alias_char[$n] $format[$n] cell count = $n\n" if ($cmd_opt{'trace'});
	    
            if ($alias_char[$n] =~ /^\//) { 
                printf LOG_FILE "Special Character $alias_char[$n]\n" if ($cmd_opt{'trace'});
                if ($alias_char[$n] =~ /(.)(.)/) {
                    $scrubbed_alias_char[1] = $1;
                    $scrubbed_alias_char[2] = $2;
                    printf LOG_FILE "1=>$scrubbed_alias_char[1] 2=>$scrubbed_alias_char[2]\n" if ($cmd_opt{'trace'});
                }
            } 
	    else {   
		if ($alias_char[$n] =~ /(.)(.)(.)/) {
		    $scrubbed_alias_char[1] = $1;
		    $scrubbed_alias_char[2] = $2;
		    $scrubbed_alias_char[3] = $3;
		}
		printf LOG_FILE "1=>$scrubbed_alias_char[1] 2=>$scrubbed_alias_char[2] 3=>$scrubbed_alias_char[3]\n" if ($cmd_opt{'trace'});
	    }
	   
	    $scrubbed_alias[$cnt_alias] = $scrubbed_alias_char[1];
	    $scrubbed_alias_format[$cnt_alias] = $format[$n] . '0';
	    printf LOG_FILE "Scrub alias = $scrubbed_alias[$cnt_alias] $cnt_alias $format[$n]\n" if ($cmd_opt{'trace'});
	    if ($scrubbed_alias_char[1] =~ /\//) {
		$scrubbed_alias[$cnt_alias] = $scrubbed_alias_char[2];
		$scrubbed_alias_format[$cnt_alias] = $format[$n] . '1';
	    } else {
		$cnt_alias = $cnt_alias+1;
		$scrubbed_alias[$cnt_alias] = $scrubbed_alias_char[3];
		$scrubbed_alias_format[$cnt_alias] = $format[$n] . '1';
	    }
	    printf LOG_FILE "Scrub alias = $scrubbed_alias[$cnt_alias] $cnt_alias $format[$n]\n" if ($cmd_opt{'trace'});
	} else {
	    $scrubbed_alias[$cnt_alias] = $alias_char[$n];
	    $scrubbed_alias_format[$cnt_alias] = $format[$n] . '0';
	    printf LOG_FILE "Scrub alias = $scrubbed_alias[$cnt_alias] $cnt_alias $scrubbed_alias_format[$cnt_alias]\n" if ($cmd_opt{'trace'});
	}
    } # end of foreach(1..$cell_count) {
    
    foreach (1..$cnt_alias) {
	$translate_count[$_] = 8;
	printf LOG_FILE "format that goes with $scrubbed_alias[$_] = $scrubbed_alias_format[$_]\n" if ($cmd_opt{'trace'});
	if (($scrubbed_alias_format[$_] =~ /\bRZ1/) || ($scrubbed_alias_format[$_] =~ /\bRO0/)) {
	    $translate_count[$_] = 4;
	}
	if ($scrubbed_alias_format[$_] =~ /dbl_stb/) {
	    $translate_count[$_] = 4;
	}
    }

########### Create Data sequence from alias character
    foreach (1..$cnt_alias) {
	if ($scrubbed_alias_format[$_] =~ /NRZ0/) { 
	    $data_seq[$_] = '0';
	    $data_seq_hash{$scrubbed_alias[$_]} = $data_seq[$_];
	}
	if ($scrubbed_alias_format[$_] =~ /NRZ1/) { 
	    $data_seq[$_] = '1';
	    $data_seq_hash{$scrubbed_alias[$_]} = $data_seq[$_];
	}
	if ($scrubbed_alias_format[$_] =~ /\bRZ1/) { 
	    $data_seq[$_] = '10';
	    $data_seq_hash4{$scrubbed_alias[$_]} = $data_seq[$_];
	}
	if ($scrubbed_alias_format[$_] =~ /\bRZ0/) { 
	    $data_seq[$_] = '00';
	    $data_seq_hash4{$scrubbed_alias[$_]} = $data_seq[$_];
	}
	if ($scrubbed_alias_format[$_] =~ /\bRO0/) {
	    $data_seq[$_] = '01';
	    $data_seq_hash4{$scrubbed_alias[$_]} = $data_seq[$_];
	}
	if ($scrubbed_alias_format[$_] =~ /\bRO1/) {
	    $data_seq[$_] = '11';
	    $data_seq_hash4{$scrubbed_alias[$_]} = $data_seq[$_];
	}
	if ($scrubbed_alias_format[$_] =~ /xcare0/) {
	    $data_seq[$_] = 'x';
	    $data_seq_hash{$scrubbed_alias[$_]} = $data_seq[$_];
	}
	if ($scrubbed_alias_format[$_] =~ /xcare1/) {
	    $data_seq[$_] = 'X';
	    $data_seq_hash{$scrubbed_alias[$_]} = $data_seq[$_];
	}
	if ($scrubbed_alias_format[$_] =~ /single_stb0/) {
	    $data_seq[$_] = 'l';
	    $data_seq_hash{$scrubbed_alias[$_]} = $data_seq[$_];
	}
	if ($scrubbed_alias_format[$_] =~ /single_stb1/) {
	    $data_seq[$_] = 'h';
	    $data_seq_hash{$scrubbed_alias[$_]} = $data_seq[$_];
	}
	if ($scrubbed_alias_format[$_] =~ /dbl_stbdd\\/) {
	    $data_seq[$_] = 'll';
	    $data_seq_hash{$scrubbed_alias[$_]} = $data_seq[$_];
	}
	if ($scrubbed_alias_format[$_] =~ /dbl_stbdD\\/) {
	    $data_seq[$_] = 'lh';
	    $data_seq_hash{$scrubbed_alias[$_]} = $data_seq[$_];
	}
	if ($scrubbed_alias_format[$_] =~ /dbl_stbDd\\/) {
	    $data_seq[$_] = 'hl';
	    $data_seq_hash{$scrubbed_alias[$_]} = $data_seq[$_];
	}
	if ($scrubbed_alias_format[$_] =~ /dbl_stbDD\\/) {
	    $data_seq[$_] = 'hh';
	    $data_seq_hash{$scrubbed_alias[$_]} = $data_seq[$_];
	}
    }
    #########  Parse out cell hash to alias hash  ###########
  
    foreach(1..$cnt_alias) {
	$alias_string = $alias_string . $scrubbed_alias[$_];
	printf LOG_FILE "$scrubbed_alias[$_] $scrubbed_alias_format[$_] translation count value $translate_count[$_] $data_seq[$_]\n" if ($trace eq 'on');
    }
    $alias_string = $alias_string . '*;';
    printf LOG_FILE "Alias String = $alias_string\n" if ($trace eq 'on');

    close(LOG_FILE) if ($trace eq 'on');
    $found_waveform = $found_waveform_table;
}

# -------------------------------------------------------------------------
#####################################################################
#
# Parse .eva file for Default waveform file
# create list of alias characters grouped in 8 cycle or 4 cycle translation sequences
#
# RZ/RO = 4 cycle
# NRZ = 8 Cycle
#
#####################################################################
sub find_default_waveform {
    open(LOG_FILE, ">df_wfm.log") if ($cmd_opt{'trace'});
    $pattern_ref_found = 'no';
    $process_ext_ref   = 'on';
    $found_cyc_info    = 'no';
    $process_cyc_info  = 'no';
    $process_flex      = 'no';
    $process_map       = 'no';
    $cyc_info_total    = 0;
    $touch_flex        = 0;
#first search EVA for pattern group/external ref either to default waveform table
 #strip .evo from pattern name

    open(EVA, "<$evafilename");
    if ($patternfilename =~ /.evo/) {
	$evo_name = $patternfilename;
	$_ = $evo_name;
	s/.evo//;
	$evo_name = $_;
#	print " Evo name = $patternfilename\n";
    }
    if ($cmd_opt{'verbose'}) {
   	print "\nSearching $evafilename for Default Waveform Object name\n" if -r $evafilename;
    }
    while (<EVA>) {
#determine whether to use pattern map syntax or flex file syntax
        if ($_ =~ /Type = Pattern/) {
            $touch_flex = 1;
            $process_flex = 'yes';
            $process_ext_ref = 'off';
            printf LOG_FILE "process_map = $process_map process flex = $process_flex $touch_flex\n" if ($trace eq 'on');
            printf LOG_FILE "$_\n" if ($trace eq 'on');
        } 
        if ($_ =~ /PatternMap/) {
            $process_map = 'yes';
            $process_ext_ref = 'off';
            printf LOG_FILE "process_map = $process_map process flex = $process_flex touch_flex = $touch_flex\n" if ($trace eq 'on');
            printf LOG_FILE "$_\n" if ($trace eq 'on');
        }
############

        if (($process_flex eq 'yes') and ($process_map eq 'yes')) {
            printf ERROR_FILE "\nBoth PatternMap and Pattern Overlays used Translator defaults to Pattern Overlay\n";
        }
			    
        if (($process_flex  eq 'yes') or ($process_map eq 'yes')) {
            @cycle_array = split;
		    
            foreach (@cycle_array) {
   #Code to process Pattern Flex Files
                if ((($_ =~ /$patternfilename/) or ($process_cyc_info eq 'yes')) and ($process_flex eq 'yes')) {
                    $process_cyc_info = 'yes';
                    $cyc_info_total++;
                    $cyc_info[$cyc_info_total] = $_;
				
                    if ($cyc_info[$cyc_info_total] =~ /\}/) {
                        $process_cyc_info = 'no';
                        $cyc_group_name = $cyc_info[$cyc_info_total-1] if ($cyc_info[$cyc_info_total-4] =~ /$patternfilename/);    
                        $cyc_info_total   = 0;
                        $ext_pat_refs     = 0;
                        $found_cyc_info   = 'yes';
                        $process_cyc_info = 'no';
                        print "Found Default Waveform Object name $cyc_group_name in $evafilename\n" if ($cmd_opt{'verbose'});
                        printf LOG_FILE "$cyc_group_name $cyc_info_total\n" if ($trace eq 'on');
                    }	
                } # end of cyc_info for .flex syntax

  #Code to process External Reference PatternMap Files
		
                if ((($_ =~ /PatternMap/) or ($process_cyc_info eq 'yes')) and ($process_map='yes')) {
                    $process_cyc_info = 'yes';
                    $cyc_info_total_map++;
                    $cyc_info[$cyc_info_total_map] = $_;
                    printf LOG_FILE "$cyc_info[$cyc_info_total_map] $cyc_info_total_map\n" if ($trace eq 'on');
                    if ($cyc_info[$cyc_info_total_map] =~ /\}/)   {
                        $process_cyc_info = 'no';
                        $cyc_group_name = $cyc_info[$cyc_info_total-2]; #if ($cyc_info[$cyc_info_total-5] =~/$evo_name/);    
                        $ext_pat_refs     = 0;
                        $found_cyc_info   = 'yes';
                        $process_cyc_info = 'no';
                        print "Found Default Waveform Object name $cyc_group_name in $evafilename\n" if ($cmd_opt{'verbose'});;
                        printf LOG_FILE "$cyc_group_name $cyc_info[$cyc_info_total-2] $cyc_info[$cyc_info_total_map-5] $evo_name\n" if ($trace eq 'on');
                        $cyc_info_total_map = 0;
                    }	
                }
            }
        }
    } #while loop
    close(EVA);

    if ($process_ext_ref eq 'on') {
        print "\nSearching for Default Waveform object name in ExternalRef'd files\n\n" if ($cmd_opt{'verbose'});

    foreach $nthFile (@enVisionFiles) {
        if ($nthFile =~ /./) {
            open(ENV_FILE, "<$nthFile") || die "Can't open enVision file : \"$nthFile\"\n";
            print "\tSearching for PatternGroup WaveformTable in \"$nthFile\"\n" if ($cmd_opt{'verbose'});

            while (<ENV_FILE>) {
                # determine whether to use PatternMap syntax or flex file syntax
                if ($_ =~ /Type = Pattern/) {
                    $touch_flex = 1;
                    $process_flex = 'yes';
                    printf LOG_FILE "process_map = $process_map process flex = $process_flex $touch_flex\n" if ($trace eq 'on');
                    printf LOG_FILE "$_\n"  if ($trace eq 'on');
                } 

                if ($_ =~ /PatternMap/) {
                    $process_map = 'yes';
                    if ($trace eq 'on'){
                        printf LOG_FILE "process_map = $process_map process flex = $process_flex touch_flex = $touch_flex\n";
                        printf LOG_FILE "$_\n";
                    }
                }

                if (($process_flex eq 'yes') and ($process_map eq 'yes')) {
                    printf ERROR_FILE "\nBoth PatternMap and Pattern Overlays used Translator defaults to Pattern Overlay\n";
                }
			    
                if (($process_flex eq 'yes') or ($process_map eq 'yes')) {
                    @cycle_array = split;
                    foreach (@cycle_array) {
   #Code to process External Reference Pattern Flex Files
                        if ((($_ =~ /$patternfilename/) or ($process_cyc_info eq 'yes')) and ($process_flex eq 'yes')) {
                            $process_cyc_info = 'yes';
                            $cyc_info_total++;
                            $cyc_info[$cyc_info_total] = $_;
				
                            if ($cyc_info[$cyc_info_total]=~/\}/)   {
                                $process_cyc_info = 'no';
                                $cyc_group_name = $cyc_info[$cyc_info_total-1] if ($cyc_info[$cyc_info_total-4] =~ /$patternfilename/);    

                                $cyc_info_total   = 0;
                                $ext_pat_refs     = 0;
                                $found_cyc_info   = 'yes';
                                $process_cyc_info = 'no';
                                print "Found Default Waveform Object name $cyc_group_name in $nthFile\n";
                                printf LOG_FILE "$cyc_group_name $cyc_info_total\n" if ($trace eq 'on');
                            }	
                        }  #End of cyc_info for flex syntax

  #Code to process External Reference PatternMap Files
		
                        if ((($_ =~ /PatternMap/) or ($process_cyc_info eq 'yes')) and ($process_map='yes')) {
                            $process_cyc_info = 'yes';
                            $cyc_info_total_map++;
                            $cyc_info[$cyc_info_total_map] = $_;

                            if ($cyc_info[$cyc_info_total_map] =~ /\}/) {
                                $process_cyc_info =' no';
                                $cyc_group_name = $cyc_info[$cyc_info_total-2]; #if ($cyc_info[$cyc_info_total-5] =~/$evo_name/);    
                                $ext_pat_refs     = 0;
                                $found_cyc_info   = 'yes';
                                $process_cyc_info = 'no';
                                print "Found Default Waveform Object name $cyc_group_name in $nthFile\n";
                                printf LOG_FILE "$cyc_group_name $cyc_info[$cyc_info_total-2] $cyc_info[$cyc_info_total_map-5] $evo_name\n" if ($trace eq 'on');
                                $cyc_info_total_map = 0;
                            }	
                        }
                    }
                }
            } # end of while (<ENV_FILE>) ...
            close(ENV_FILE);
        }
        last if ($found_cyc_info eq 'yes');
    } # end of foreach $nthFile (@enVisionFiles)
    }

#strip quotes off of Default waveform table
    if ($found_cyc_info = 'yes') {
	$_ = $cyc_group_name;
	s/\"//g;
	s/;//;     #flex strip
	s/,//;     #pattern map strip
	$cyc_group_name = $_;
	print "Default WaveformTable name = $cyc_group_name\n";
    }

    close(LOG_FILE) if ($trace eq 'on');
    $cyc_group_name;
}

# -------------------------------------------------------------------------
###########################################################
#  Pass1_XOR of vector translation: stretch repeats, count vectors,
#  determine if its a 4 cycle or 8 cycle translation
###########################################################
sub Pass1_HSXOR {
    open(LOG_FILE, ">pass_one.log") if ($cmd_opt{'trace'});
    open(EVO, "<$patternfilename");

    if ($patternfilename =~ /(.+)\/(.+)$/) {
        $PathName = $1;
        $FileName = $2;
        $pattern_output_file_name = "$1/HSXOR_" . $FileName;
    } else {
        $pattern_output_file_name = 'HSXOR'.$patternfilename;
    }
    print "Output HSXOR Pattern Name = $pattern_output_file_name\n";
    open(OUT_FILE, ">$pattern_output_file_name") || die "Can't open output file name for pattern translation\n";

    $start_time_Pass1 = time;
    print "Pass(1) through $patternfilename started ...\n";
    $add_vectors    = 0;
    $process_vector = 0;
    
    while (<EVO>) {
	chomp($_);

        # Remove /* ... */ remarks ...
        if ($_ =~ /\/\*/) {
            if ($_ =~ s/\/\*(.*)\*\///) {} else {
                while ($_ !~ /\*\//) {
                    $_ .= <EVO>;
                    chomp($_);
                }
                $_ =~ s/\/\*(.*)\*\///;
            }
        }
        
	printf OUT_FILE "$_\n" if (($_ !~ /\*/) and ($process_vector == 0));
	$process_vector = 1 if ($_ =~ /\*/);
	if ($process_vector == 1) {
            @vector_array = split;
            $word_count = 0;
            $vector_count++;
            $vector_track_count = $vector_count if ($_ =~ /\*/);
            foreach (@vector_array) {
                $word_count++;
                $vector_info[$vector_count]{$word_count} = $_;
                $vector_word_count[$vector_count] = $word_count;
            }   
        }
    } # end of while (<EVO>) ...

    # Process multi field vectors 
    foreach (1..$vector_count) {
	$first_vector_field = 0;
	$last_vector_field = 0;
	$final_data_word = 0;
	$vector_field = 0;
	for ($j = 1; $j <= $vector_word_count[$_]; $j++) {
	    if ($vector_info[$_]{$j} =~ /^\*/) { 
		$first_vector_field = 1;
		$vector_field++;
		$field_data[$vector_field] = $vector_info[$_]{$j};
	    }
	    if ($vector_info[$_]{$j} =~ /;$/) {
		$last_vector_field = 1;
	    }
	    if (($vector_info[$_]{$j} =~ /\*$/) or ($vector_info[$_]{$j} =~ /\*;$/)) {
		$final_data_word = 1;
		$vector_field++ if ($j > 1);
		$field_data[$vector_field] = $vector_info[$_]{$j} if ($j > 1);
	    }
	    if ((($first_vector_field == 1) and ($last_vector_field == 0)) and ($vector_info[$_]{$j} !~ /\*/)) { 
		$vector_field++ if (($j > 1) and ($final_data_word != 1));
		$field_data[$vector_field] = $vector_info[$_]{$j} if (($j > 1) and ($final_data_word != 1));
	    }
	}
	if ($vector_field > 1) {
	    printf LOG_FILE "Total real vector fields = $vector_field \n" if ($trace eq 'on');
	    for ($n = 1; $n <= $vector_field;$n++) {
		$word[$n] = $word[$n-1].$field_data[$n];
	    }
	    for ($k = 1; $k <= $vector_field; $k++) {
		$vector_info[$_]{1} = $word[$vector_field];
	    }
	    $rest_of_vector = ($vector_word_count[$_] - $vector_field) + 1;
	    for ($m = 2; $m <= $rest_of_vector; $m++) {
		$vector_info[$_]{$m} = $vector_info[$_]{($m+$vector_field)-1};
	    }
            $vector_word_count[$_] = $vector_word_count[$_] - $vector_field + 1;  
	}
    }
    
    foreach (1..$vector_count) {
	for ($z = 1; $z <= $vector_word_count[$_]; $z++) {
	    $pass_one_vecs[$_]{$z} = $vector_info[$_]{$z} if ($vector_info[$_]{$z} !~ /\}/);  #Intialize pass one vecs;
	    printf LOG_FILE "$pass_one_vecs[$_]{$z}" if ($trace eq 'on');
	}
	printf LOG_FILE "\n" if ($trace eq 'on');
    }
    
    foreach (1..$vector_count) {
	$search_tag{$_} = 1 if ($vector_word_count[$_] > 1);
    }
    
    while (($key, $value) = each %search_tag) {
	if ($value == 1) {
	    $process_count++;
	    $pre_process_info[$process_count] = $key;
#	    printf LOG_FILE "Vector line to process = $key\n"  if ($trace eq 'on');
	}
    }

############################### process repeat _counts ########
#
###############################################################
    print "Process_count = $process_count\n" if ($cmd_opt{'verbose'});
    for ($j = 1; $j <= $process_count; $j++) {
	printf LOG_FILE "Word count for target vector $pre_process_info[$j] = $vector_word_count[$pre_process_info[$j]] $process_count\n" if ($trace eq 'on');
	for ($i = 1; $i <= $vector_word_count[$pre_process_info[$j]]; $i++) {
	    if ($vector_info[$pre_process_info[$j]]{$i} =~ /rpt/i) { 
		$rpt_total++;
		$rpt_cnt = $vector_info[$pre_process_info[$j]]{$i+1};
		$rpt_vector_location[$rpt_total] = $pre_process_info[$j];
		$_ = $rpt_cnt;
		s/>//;
		$process_rpt = 'yes';
		$rpt_cnt{$pre_process_info[$j]} = $_;
		printf LOG_FILE "Repeat Count = $rpt_cnt{$pre_process_info[$j]} on Vector $rpt_vector_location[$rpt_total]\n" if ($trace eq 'on');
	    }
	}
    }
    print "Stretching Repeat vectors\n" if ($cmd_opt{'verbose'});
    for ($j = 1; $j <= $rpt_total; $j++) {
	$vector_offset[$j] = $rpt_vector_location[$j];
	printf LOG_FILE "Repeat vector sequence $j offset vector $vector_offset[$j]\n" if ($trace eq 'on');
    }
    $j = 0;
    
    if ($process_rpt eq 'yes') {
        @vector_offset = sort @vector_offset;
        foreach (@vector_offset) {
            if ($_ =~ /./) {
                $vector_offset_count++;
                printf LOG_FILE "Sorted Repeat vector sequence $vector_offset_count offset vector $vector_offset[$vector_offset_count]\n" if ($trace eq 'on');
            }
        }
        $j = 0;
        $k = 0;
        # $vector_offset_count=1;
        $add_vectors = 0;
        $now = `date`;
        print "Stretching Repeat vectors at $now\n" if ($cmd_opt{'verbose'});
        $rpt_indx = 1;
        foreach(1..$vector_track_count) {
            $j++;
            $k++;
            for ($i = 1; $i <= $vector_word_count[$j]; $i++){
	    
                if ($vector_info[$j]{$i} =~ /<rpt/) {
                    $_= $vector_info[$j]{$i};
                    s/<rpt//;
                    $vector_word_count[$j] = $vector_word_count[$j]-2;
	
                    $vector_info[$j]{$i} = $_;
 
                }
	    	$vector_word_count[$k] = $vector_word_count[$j];
                $pass_one_vecs[$k]{$i} = $vector_info[$j]{$i};
                printf LOG_FILE "$pass_one_vecs[$k]{$i} k = $k j = $j word count = $vector_word_count[$j]" if ($trace eq 'on');
            }
	    
            if ($vector_offset[$rpt_indx] == $j) {
                $rpt_indx++;
                printf LOG_FILE "rpt marker = $rpt_cnt{$j} $vector_word_count[$j]\n" if ($trace eq 'on');
                $cntdn = $rpt_cnt{$j}-1;
                printf LOG_FILE "\nRpt count = $cntdn j = $j\n" if ($trace eq 'on');
                for ($a = 1; $a <= $cntdn; $a++) {
                    $k = $j+$a+$add_vectors;
                    $vector_offset_count++;
                    for ($b = 1; $b <= $vector_word_count[$j]; $b++) {
                        $pass_one_vecs[$k]{$b} = $vector_info[$j]{$b};
                        $vector_word_count_offset[$k] = $vector_word_count[$j];
                        printf LOG_FILE "$pass_one_vecs[$k]{$b} !k = $k !j = $j  word count = $vector_word_count_offset[$k]" if ($trace eq 'on');
                    }
                    printf LOG_FILE "\n" if ($trace eq 'on');
                }
                $add_vectors = $add_vectors+$cntdn;
            } else {
                printf LOG_FILE "\n" if ($trace eq 'on');
            }
        }
        #print "Test Vector $pass_one_vecs[6]{1}\n";	    
    
        foreach(1..($vector_track_count+$add_vectors)) {
            if (defined($vector_word_count_offset[$_])) {
                $shift_count++;
                $shifted_vector_word_count[$shift_count+$_] = $vector_word_count_offset[$_];  
            } else { 
                $shifted_vector_word_count[$shift_count+$_]=$vector_word_count[$_-($shift_count+1)];
            }
            printf LOG_FILE "Offset vector count = $vector_word_count_offset[$_] Vector Count = $_ Final Word count = $shifted_vector_word_count[$_]\n" if ($trace eq 'on');
        }
    }

################## Search for Alias  translation compression ratio #################
#
#
####################################################################################
    foreach (1..$total_signals_in_header) {
	printf LOG_FILE "pin name $signal_header_pin_name[$_] pin name $translation_pin_field[$_] pin count $_ xor bit $translation_bit{$signal_header_pin_name[$_]}\n"  if ($trace eq 'on');
	if ($translation_bit{$signal_header_pin_name[$_]} == 1) {
	    print "Translation pin = $signal_header_pin_name[$_] pin pair = $pair{$signal_header_pin_name[$_]} pattern bit = $_\n" if ($cmd_opt{'verbose'});
	    $translate_bit_count++;
	    $translate_bit_info[$translate_bit_count] = $_;
	    printf LOG_FILE "Translation pin = $signal_header_pin_name[$_] pattern bit = $translate_bit_info[$translate_bit_count] $translate_bit_count\n"  if ($trace eq 'on');
	}
    }

################## Search for Alias  translation compression ratio #################
#
#
####################################################################################

    $i = 0;
    $vector_track_count = $vector_track_count+$add_vectors;
    $found_match = 'no';
    foreach (1..$vector_track_count) {
	$i++;
	$compression_ratio = 8;
	printf LOG_FILE "$pass_one_vecs[$_]{1} $translate_bit_count $cnt_alias\n" if ($trace eq 'on');
	for ($j = 1; $j <= $translate_bit_count; $j++) {
	    $match_index = $translate_bit_info[$j]+1;    #Offfset bit field by one to compensate for * character
            if ($pass_one_vecs[$i]{1} =~ /(.){$match_index}/) {
                $match_char[$j] = $1;
                for ($n = 1; $n <= $cnt_alias; $n++) {
                    if ($match_char[$j] =~ /$scrubbed_alias[$n]/) {
                        $found_match = 'yes';
                        if ($translate_count[$n] == 4) {
                            $compression_ratio = 4;
                        }
                    }
                }
                if ($found_match eq 'no') {
                    printf ERROR_FILE "Found undefined character $match_char[$j] in $patternfilename:\n";
                    printf "Cannot start Pass(2) of HSXOR translation\n";
                }
            }
            printf LOG_FILE "Pertinent translate bit # $match_char[$j] $translate_bit_info[$j] $compression_ratio\n" if ($trace eq 'on');
        }
        last if ($compression_ratio == 4);
    }

    printf LOG_FILE "Vector_count in $patternfilename = $vector_track_count\n" if ($trace eq 'on');
    printf LOG_FILE "Compression ratio = $compression_ratio\n" if ($trace eq 'on');

############################## Pad vectors #########
#add to last vector to match compression ration to rpt cnts.
# 
####################################################
    $pad_count = 0;
    $pad_count = ($compression_ratio-($vector_track_count % $compression_ratio)) if ($vector_track_count % $compression_ratio != 0 ) ;

    printf LOG_FILE "Need to add $pad_count to vector list to match compression ratio in pattern count $vector_track_count word count = $vector_word_count[$vector_track_count]\n" if ($trace eq 'on');
    if ($pad_count > 0) {
	if ($cmd_opt{'verbose'}) {
            print "Need to add $pad_count to vector list to match compression ratio $compression_ratio in pattern count $vector_track_count\n";
            print "Pad Vector from location $vector_track_count: word count $vector_word_count[$vector_track_count]\n";
            print "$pass_one_vecs[$vector_track_count]{1}\n";     
        }
	for ($n = 1; $n <= $pad_count; $n++) {
	    $tt++;
            for ($i = 1; $i <= $vector_word_count_offset[$vector_track_count]; $i++){
                $vector_word_count_offset[$vector_track_count+$n] = $vector_word_count_offset[$vector_track_count];
                $pass_one_vecs[$vector_track_count+$n]{$i} = $pass_one_vecs[$vector_track_count]{$i};
                print "adding vector $vector_track_count+$n\n" if ($cmd_opt{'verbose'});
            }
	    print "\n";
        }
    }
    $final_vector_count = $vector_track_count+$tt;
    foreach (1..$final_vector_count) {
	printf LOG_FILE "$pass_one_vecs[$_]{1} $_\n" if ($trace eq 'on');
    }
    $stop_time_Pass1 = time;
    print "Pass(1) through $patternfilename completed (", ($stop_time_Pass1-$start_time_Pass1), "sec) with VectorCount = $final_vector_count\n";
    print "\nPass(2) compression ratio :: Sequence of $compression_ratio vectors will be used to generate HSXOR Waveform mapping\n" if ($cmd_opt{'verbose'});

    close(EVO);
    close(LOG_FILE) if ($cmd_opt{'trace'});
 
    $pass_one_status = -1;
    $pass_one_status = 1 if ($found_match eq 'yes');
}

# -------------------------------------------------------------------------
################# pass two takes information from pass one and
#                 creates a waveform map for each translatable drive or strobe sequence
#
#####################################################################
sub Pass2_HSXOR {
    open(LOG_FILE, ">pass_two.log") if ($cmd_opt{'trace'});
    $n = 0;
#  $final_vector_count=400;  #commented out, used to debug vectors
    $process_2p_count = 0;

    print "Pass(2) will search through $total_signals_in_header signal pins on $final_vector_count vectors in $patternfilename\n" if ($cmd_opt{'verbose'});

    $target_count = $final_vector_count/$compression_ratio;
    while ($process_2p_count < $final_vector_count ){ # process vectors in compression ratio chunks (< sign rather than <=. Prevent overrun on last vector!!
	printf LOG_FILE "Process vector Count = $process_2p_count\n" if ($cmd_opt{'trace'});
	$xor_field_count = 1;
	for ($n = 1; $n <= $total_signals_in_header+2; $n++) {  #add 2 to SignalHeader to process all real bits around *..* format
            $alias_ok       = 'no';
            $alias_sequence = undef; 
            $data_sequence  = undef;
            $found_dbl_bit  = 'no';
            $xor_bit_set    = 'no';
            $stb_format     = 'no';
            $dbl_stb_format = 'no';
            for ($align_cycle = 1; $align_cycle <= $compression_ratio; $align_cycle++) {
                $process_vector = $process_2p_count+$align_cycle;
                $total_process_count++;

                if ($pass_one_vecs[$align_cycle+$process_2p_count]{1} =~ /\$/) { next; }    # skip over labels ($a_label)
                
                if ($pass_one_vecs[$align_cycle+$process_2p_count]{1} =~ /(.){$n}/) {                   #first character in vector should be a "*"
                    $build_alias[$align_cycle] = $1;
	
#Error Check alias characters to see if they exist in data base#####
####################################################################

# FSYNCA      RCAP        RDA3N       RDC3P       RDD3N       TXAP        LOOPTN      SEL_EN       TCCN         TDB2P 
#  FSYNCB      RCAN        RDA2N       RDC2P       RDD2N       TXAN        MDEN        RPTN         TCDP         TDB1P
#   FSYNCC      RCBP        RDA1N       RDC1P       RDD1N       TXBP        OIFM        RSTN         TCDN %       TDB0P %
#    FSYNCD %    RCBN        RDA0N %     RDC0P       RDD0N %     TXBN        PRBSEN      TSTM          RXAP        TDC3P 
#     LIA         RCCP        RDB3P       RDC3N       TCIAP       TXCP        PRBSSEL     VSR %         RXBP        TDC2P 
#      LIB         RCCN        RDB2P       RDC2N       TCIAN       TXCN        PRE1         RFCP         RXCP        TDC1P 
#       LIC         RCDP        RDB1P       RDC1N       TCIBP       TXDP        PRE2         RFCN         RXDP %      TDC0P %
#        LID %       RCDN %      RDB0P       RDC0N %     TCIBN       TXDN %      PSYNC        TCAP         TDA3P       TDD3P 
#         LOSA        RDA3P       RDB3N       RDD3P       TCICP       DISTRIB     RDON         TCAN         TDA2P       TDD2P 
#          LOSB        RDA2P       RDB2N       RDD2P       TCICN       ENABLE      REFSEL       TCBP         TDA1P       TDD1P 
#           LOSC        RDA1P       RDB1N       RDD1P       TCIDP       FRAMEN      SELB         TCBN         TDA0P %     TDD0P %
#            LOSD %      RDA0P       RDB0N %     RDD0P       TCIDN %     LLOOPN      SELC         TCCP         TDB3P        SCOPE
#                                                                                           pnpnpnpnpn pppppppppppppppppppp
#*MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM0000F0000000FF000FF00 CCCCCCCCCC dddddddddddddddddddd 0*
#*xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx000000000000000000000               fffffffffffffffff 0*
                    if ($build_alias[$align_cycle] =~ /[$alias_string]/) {
                        $alias_ok = 'yes';
                    } else {
                        printf ERROR_FILE "We didn't tag it $build_alias[$align_cycle] $alias_string\n";
                        $alias_ok = 'no';
                    }

                    if ($alias_ok eq 'no') {
                        printf ERROR_FILE "Unknown alias character $build_alias[$align_cycle] found at vector number $process_vector in file $patternfilename\n";
                        die "Unknown alias character $build_alias[$align_cycle] found at vector number $process_vector in file $patternfilename\n";
                    }
                }	
	    
                $alias_sequence = $alias_sequence.$build_alias[$align_cycle];  
                $field = $n-1;
                if (($translate_bit_info[$xor_field_count] == $field) and ($compression_ratio == 4)) {
                    $data_sequence = $data_sequence.$data_seq_hash4{$build_alias[$align_cycle]};
                    while (($key,$value) = each %data_seq_hash4) {
                        if ($key =~ /$build_alias[$align_cycle]/) {
                            $found_dbl_bit = 'yes';
                        }
                        if ($value =~ /stb\b/) {
                            printf LOG_FILE "Strobe alias = $value on format $key\n" if ($trace eq 'on');
                            $stb_format = 'yes';
                        }
                        if ($value =~ /\bdbl_stb/) {
                            printf LOG_FILE "Double Strobe alias = $value on format $key\n" if ($trace eq 'on');
                            $dbl_stb_format = 'yes';
                        }
                    }
                    if (($found_dbl_bit eq 'no') and ($compression_ratio == 4)) {
                        $data_sequence = $data_sequence.$data_seq_hash{$build_alias[$align_cycle]};
                        $data_sequence = $data_sequence.$data_seq_hash{$build_alias[$align_cycle]};
                    }
                } else {
                    $data_sequence = $data_sequence.$data_seq_hash{$build_alias[$align_cycle]};	
                    if ($data_sequence =~ /[lh]/) {
                        $stb_format = 'yes';
                    }
                }
            }
################ Create bit sequence for each alias sequence ####################
#                                                                               #
#################################################################################
            $field = $n-1;
            if ($translate_bit_info[$xor_field_count] == $field) {
#	    printf LOG_FILE "Xor translation on field $translate_bit_info[$xor_field_count] = $field $alias_sequence $data_sequence pin_name = $signal_header_pin_name[$n-1]\n" if ($trace eq 'on');
                $xor_field_count++ ;
                $xor_bit_set = 'yes';
            }

##################################################################################
#
#          Call outs to sub routines that set the match the data sequence and 
#          create the HSXOR alias character pair and matching non HSXOR bit sequence
#
##################################################################################
            $alias_found = 0;
            $entry[$n]   = 0;   #initial value set to zero for entry condition on xor sequence.

            if ($xor_bit_set eq 'no') {
                # printf LOG_FILE "Checking slow speed alias on field $n using alias sequence $alias_sequence and data sequence $data_sequence" if ($trace eq 'on');
                &meta_characters;

                $found_drive_alias = &p_slow_speed_alias($signal_header_pin_name[$n-1]) if ($stb_format eq 'no');
                # printf LOG_FILE "Alias found = $alias_found found_alias=$found_alias strobe_format= $stb_format pin name = $signal_header_pin_name[$n-1]\n" if ($trace eq 'on');
                $found_stb_alias= &p_slow_speed_stb_alias($signal_header_pin_name[$n-1]) if ($stb_format eq 'yes');
                if ($trace eq 'on') {
                    # printf LOG_FILE "Slow speed stb alias found\n" if ($found_stb eq 'yes');
                }
                if ($alias_found == 0) {                           # No data sequence matched
                    $enV_alias_char = ' '; 
                    printf OUT_FILE "$enV_alias_char";
                    printf ERROR_FILE "Undefined slow speed data sequence $data_sequence found at vector location $process_2p_count in pattern field $n \n";
                }
            }
            if ($xor_bit_set eq 'yes'){
                if ($dbl_stb_format eq 'no') {
                    &p_xor_data_alias_1($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);   #entry values are set to $n=> SignalHeader count,column
                    &p_xor_data_alias_2($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                    &p_xor_data_alias_3($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                    &p_xor_data_alias_4($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                    &p_xor_data_alias_5($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                    &p_xor_data_alias_6($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                    &p_xor_data_alias_7($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                    &p_xor_data_alias_8($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                }
                if  ($dbl_stb_format eq 'yes') {
                    &p_xor_stb_alias_1($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);   #entry values are set to $n=> SignalHeader count,column
                    &p_xor_stb_alias_2($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                    &p_xor_stb_alias_3($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                    &p_xor_stb_alias_4($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                    &p_xor_stb_alias_5($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                    &p_xor_stb_alias_6($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                    &p_xor_stb_alias_7($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                    &p_xor_stb_alias_8($n, $signal_header_pin_name[$n-1], $pair{$signal_header_pin_name[$n-1]}) if ($alias_found == 0);
                }
	
                if ($alias_found == 0) {                           # No data sequence matched
                    $enV_alias_char = '  '; 
                    printf OUT_FILE "$enV_alias_char";
                    printf ERROR_FILE "Undefined HSXOR data sequence found at vector location $process_2p_count in pattern field $n \n";
                }
                $n = $n+1; # skip next column, should be differential pair
            }
        }
	$loop_count++;
	$process_2p_count = $process_2p_count+$compression_ratio;
	printf OUT_FILE " HSXOR_TSO;";
	printf OUT_FILE " \"$process_2p_count $loop_count\"" if ($trace eq 'on');
	printf OUT_FILE "\n";
	if ($process_2p_count % 5000 == 0) {
	    $now = `date`;
	    chomp($now);
	    $create_total = $target_count-$loop_count;
	    print "Finished creating $loop_count\($final_vector_count\) HSXOR vectors at $now: Total vectors still to create: $create_total\n" if ($cmd_opt{'verbose'});
	}
    }
    printf LOG_FILE "Total number of looks at the vector bits = $total_process_count\n" if ($trace eq 'on');

    printf OUT_FILE "\}\n";
    close(LOG_FILE) if ($trace eq 'on');
    close(OUT_FILE);
} # end of pass two  

# -------------------------------------------------------------------------
#################################################################
#    Subroutine to create meta characters in output pattern file#
#################################################################

sub meta_characters {
  printf LOG1 "$alias_sequence $data_sequence\n";
    if ($alias_sequence =~ /\*\*\*\*/) {
	printf OUT_FILE "*";
	$alias_found++;
    }
}


# -------------------------------------------------------------------------

# -------------------------------------------------------------------------

# -------------------------------------------------------------------------

# -------------------------------------------------------------------------



    


sub p_slow_speed_alias {

#create and print out slow speed input pin alias characters 

    if ($data_sequence =~/\b0000\b/) {
	$enV_alias_char = '0';                             # Alias char 1
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
#	    print LOG_FILE "Test pin = $_[0] pin list for alias $enV_alias_char $pinlist{$enV_alias_char}\n" if ($trace eq 'on');
	    if (m/$target/) {}
	    else {
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}
    }
  
    if ($data_sequence =~/\b0001\b/){                          # Alias char 2
	$enV_alias_char = '1';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}
    }

    if ($data_sequence =~/\b0010\b/){                          # Alias char 3
	$enV_alias_char = '2';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\b0011\b/){                          # Alias char 4                          
	$enV_alias_char = '3';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\b0100\b/){                         # Alias char 5
	$enV_alias_char = '4';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\b0101\b/){                        # Alias char 6
	$enV_alias_char = '5';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {
		$pinlist{$enV_alias_char}=$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}=$pinlist{$enV_alias_char}.$target;
	    }
	}
	else {
	    $pinlist{$enV-alias_char} = $target;
	}
    }
    
    if ($data_sequence =~/\b0110\b/){                       # Alias char 7
	$enV_alias_char = '6';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}
    }
    
    if ($data_sequence =~/\b0111\b/){                         # Alias char 8
	$enV_alias_char = '7';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~ /\b1000\b/){                        #Alias Char 9
	$enV_alias_char = '8';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {
		$pinlist{$enV_alias_char}=$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}=$pinlist{$enV_alias_char}.$target;
	    }
	}
	else {
	    $pinlist{$enValias_char} = $target;
	}
    }
    
    if ($data_sequence =~/\b1001\b/){                           # Alias char 10
	$enV_alias_char = '9';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\b1010\b/){                        # Alias char 11
	$enV_alias_char = 'A';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\b1011\b/){                          # Alias char 12
	$enV_alias_char = 'B';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~ /\b1100\b/){                         # Alias char 13
	$enV_alias_char = 'C';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\b1101\b/){                         # Alias char 14
	$enV_alias_char = 'D';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}


    }
    
    
    if ($data_sequence =~/\b1110\b/){                      # Alias char 15
	$enV_alias_char = 'E';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\b1111\b/){                 # Alias 16 
	$enV_alias_char = 'F';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\bxxxx\b/){                #alias character 17          
	$enV_alias_char = 'x';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bXXXX\b/){                         
	$enV_alias_char = 'X';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	}

    }

    $found_drive_alias= 'yes' if ($alias_found ==1);
}



sub p_slow_speed_stb_alias {

#create and print out slow speed input pin alias characters 

    if ($data_sequence =~/\bllll\b/) {
	$enV_alias_char = '0';                             # Alias char 1
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}
  
    }
  
    if ($data_sequence =~/\blllh\b/){                          # Alias char 2
	$enV_alias_char = '1';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\bllhl\b/){                          # Alias char 3
	$enV_alias_char = '2';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\bllhh\b/){                          # Alias char 4
	$enV_alias_char = '3';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\blhll\b/){                         # Alias char 5
	$enV_alias_char = '4';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\blhlh\b/){                        # Alias char 6
	$enV_alias_char = '5';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\blhhl\b/){                       # Alias char 7
	$enV_alias_char = '6';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\blhhh\b/){                         # Alias char 8
	$enV_alias_char = '7';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~ /\bhlll\b/){                        #Alias Char 9
	$enV_alias_char = '8';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\bhllh\b/){                           # Alias char 10
	$enV_alias_char = '9';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\bhlhl\b/){                        # Alias char 11
	$enV_alias_char = 'A';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\bhlhh\b/){                          # Alias char 12
	$enV_alias_char = 'B';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~ /\bhhll\b/){                         # Alias char 13
	$enV_alias_char = 'C';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\bhhlh\b/){                         # Alias char 14
	$enV_alias_char = 'D';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    
    if ($data_sequence =~/\bhhhl\b/){                      # Alias char 15
	$enV_alias_char = 'E';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\bhhhh\b/){                 # Alias 16
	$enV_alias_char = 'F';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\bxxxx\b/){                #alias character 17          
	$enV_alias_char = 'x';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bXXXX\b/){                         #18
	$enV_alias_char = 'X';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\blllx\b/){                 # Alias 19
	$enV_alias_char = 'G';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    
    if ($data_sequence =~/\bllhx\b/){                 # Alias 20 
	$enV_alias_char = 'H';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\blhlx\b/){                 # Alias 21 
	$enV_alias_char = 'I';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\blhhx\b/){                 # Alias 22 
	$enV_alias_char = 'J';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bhllx\b/){                 # Alias 23 
	$enV_alias_char = 'K';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bhlhx\b/){                 # Alias 24 
	$enV_alias_char = 'L';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\bhhlx\b/){                 # Alias 25 
	$enV_alias_char = 'M';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bhhhx\b/){                 # Alias 26 
	$enV_alias_char = 'N';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bllxl\b/){                 # Alias 27 
	$enV_alias_char = 'O';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bllxh\b/){                 # Alias 28 
	$enV_alias_char = 'P';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\blhxl\b/){                 # Alias 29 
	$enV_alias_char = 'Q';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\blhxh\b/){                 # Alias 30 
	$enV_alias_char = 'R';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bhlxl\b/){                 # Alias 31 
	$enV_alias_char = 'S';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bhlxh\b/){                 # Alias 32 
	$enV_alias_char = 'T';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\bhhxl\b/){                 # Alias 33 
	$enV_alias_char = 'U';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bhhxh\b/){                 # Alias 34 
	$enV_alias_char = 'V';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    } 
    if ($data_sequence =~/\blxll\b/){                 # Alias 35 
	$enV_alias_char = 'W';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\blxlh\b/){                 # Alias 36 
	$enV_alias_char = 'Y';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\blxhl\b/){                 # Alias 37 
	$enV_alias_char = 'Z';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\blxhh\b/){                 # Alias 38 
	$enV_alias_char = 'a';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bhxll\b/){                 # Alias 39 
	$enV_alias_char = 'b';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bhxlh\b/){                 # Alias 40 
	$enV_alias_char = 'c';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\bhxhl\b/){                 # Alias 41 
	$enV_alias_char = 'd';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bhxhh\b/){                 # Alias 42 
	$enV_alias_char = 'e';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }           
     
    if ($data_sequence =~/\bxlll\b/){                 # Alias 43 
	$enV_alias_char = 'f';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bxllh\b/){                 # Alias 44 
	$enV_alias_char = 'g';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\bxlhl\b/){                 # Alias 45 
	$enV_alias_char = 'h';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bxlhh\b/){                 # Alias 46 
	$enV_alias_char = 'i';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bxhll\b/){                 # Alias 47 
	$enV_alias_char = 'j';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bxhlh\b/){                 # Alias 48 
	$enV_alias_char = 'k';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\bxhhl\b/){                 # Alias 49 
	$enV_alias_char = 'l';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bxhhh\b/){                 # Alias 50 
	$enV_alias_char = 'm';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }           
    if ($data_sequence =~/\bxxll\b/){                 # Alias 47 
	$enV_alias_char = 'n';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bxxlh\b/){                 # Alias 48 
	$enV_alias_char = 'o';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\bxxhl\b/){                 # Alias 49 
	$enV_alias_char = 'p';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bxxhh\b/){                 # Alias 50 
	$enV_alias_char = 'q';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }           
    if ($data_sequence =~/\bllxx\b/){                 # Alias 47 
	$enV_alias_char = 'r';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\blhxx\b/){                 # Alias 48 
	$enV_alias_char = 's';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\bhlxx\b/){                 # Alias 49 
	$enV_alias_char = 't';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bhhxx\b/){                 # Alias 50 
	$enV_alias_char = 'u';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }           
    if ($data_sequence =~/\bxlxl\b/){                 # Alias 51 
	$enV_alias_char = 'v';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bxlxh\b/){                 # Alias 52
	$enV_alias_char = 'w';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }

    if ($data_sequence =~/\bxhxl\b/){                 # Alias 53 
	$enV_alias_char = 'y';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
    if ($data_sequence =~/\bxhxh\b/){                 # Alias 54 
	$enV_alias_char = 'z';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }           

 if ($data_sequence =~/\bxxxh\b/){                 # Alias 55 
	$enV_alias_char = '!';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }              

 if ($data_sequence =~/\bxxhx\b/){                 # Alias 56 
	$enV_alias_char = '@';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }              
 if ($data_sequence =~/\bxhxx\b/){                 # Alias 57 
	$enV_alias_char = '%';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }              

 if ($data_sequence =~/\bhxxx\b/){                 # Alias 58 
	$enV_alias_char = '^';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }
              
 if ($data_sequence =~/\bxxxl\b/){                 # Alias 59 
	$enV_alias_char = '+';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }              
if ($data_sequence =~/\bxxlx\b/){                 # Alias 60
	$enV_alias_char = '=';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }              
if ($data_sequence =~/\bxlxx\b/){                 # Alias 61 
	$enV_alias_char = '?';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }              
if ($data_sequence =~/\blxxx\b/){                 # Alias 62 
	$enV_alias_char = '.';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }              
    if ($data_sequence =~/\bhxhx\b/){                 # Alias 63 
	$enV_alias_char = '&';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }           
    if ($data_sequence =~/\blxlx\b/){                 # Alias 64 
	$enV_alias_char = '~';
	printf OUT_FILE "$enV_alias_char";
	$alias_found++;
	$target=$_[0];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$stb_pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $stb_pinlist{$enV_alias_char}.$target;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	}

    }           

$found_stb='yes' if ($alias_found ==1);
############# Combination mask strobe waveforms ##########################
}


####################################################################
#    Subroutine to create meta characters in output pattern file   #
#            Bits 00000000 - 00011111                              #
####################################################################

sub p_xor_data_alias_1 {
    if ($data_sequence =~/xxxxxxxx/) {       #xxxxxxxx
	if ($entry[$_[0]] == 0) {
	    $enV_alias_char = 'xx';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]] = 0;
	}
	$target = $_[1];
	$target_pair = $_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_ = $pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
            }
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
    }

    if ($data_sequence =~/XXXXXXXX/)  {       #XXXXXXXX
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'XX';
	    printf  OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	}
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
		    
    }

    if ($data_sequence =~/00000000/)  {       #00000000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '00';
	    printf  OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'FF';
		  printf FILE_out "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }

		    
    if ($data_sequence =~/00000001/){       #00000001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '01';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'FE';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
		    
    if ($data_sequence =~/00000010/){       #00000010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '11';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'EE';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00000011/){       #00000011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '10';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'EF';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00000100/){       #00000100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '13';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'EC';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00000101/){       #00000101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '12';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'ED';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/00000110/){       #00000110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '02';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'FD';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00000111/){       #00000111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '03';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'FC';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00001000/){       #00001000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '33';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'CC';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00001001/){       #00001001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '32';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'CD';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00001010/){       #00001010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '22';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'DD';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00001011/){       #00001011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '23';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'DC';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00001100/){       #00001100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '20';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'DF';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00001101/){       #00001101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '21';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'DE';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00001110/){       #00001110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '31';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'CE';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00001111/){       #00001111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '30';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'CF';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00010000/){       #00010000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '37';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'C8';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00010001/){       #00010001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '36';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'C9';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00010010/){       #00010010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '26';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'D9';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00010011/){       #00010011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '27';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'D8';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00010100/){       #00010100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '24';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'DB';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00010101/){       #00010101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '25';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'DA';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/00010110/){       #00010110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '35';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'CA';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00010111/){       #00010111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '34';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'CB';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00011000/){       #00011000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '04';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'FB';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00011001/){       #00011001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '05';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'FA';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00011010/){       #00011010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '15';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'EA';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00011011/){       #00011011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '14';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'ED';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00011100/){       #00011100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '17';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'E8';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00011101/){       #00011101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '16';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'E9';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00011110/){       #00011110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '06';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'F9';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00011111/){       #00011111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '07';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'F8';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }

}    
    

###########################################################################
#
#                       Data bit xor pairs - 20-3F
#
###########################################################################



sub p_xor_data_alias_2 {
    
    if ($data_sequence =~/00100000/){       #00100000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '77';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '88';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00100001/){       #00100001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '76';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '89';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00100010/){       #00100010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '66';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '99';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00100011/){       #00100011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '67';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '98';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00100100/){       #00100100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '64';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '9B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00100101/){       #00100101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '65';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '9A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00100110/){       #00100110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '75';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '8A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00100111/){       #00100111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '74';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '8B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00101000/){       #00101000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '44';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'BB';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00101001/){       #00101001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '45';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'BA';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00101010/){       #00101010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '55';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'AA';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00101011/){       #00101011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '54';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'AB';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/00101100/){       #00101100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '57';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'A8';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00101101/){       #00101101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '56';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'A9';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00101110/){       #00101110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '46';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'B9';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00101111/){       #00101111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '47';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'B8';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00110000/){       #00110000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '40';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'BF';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00110001/){       #00110001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '41';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'BE';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/00110010/){       #00110010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '51';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'AE';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00110011/){       #00110011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '50';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'AF';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00110100/){       #00110100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '53';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'AC';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00110101/){       #00110101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '52';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'AD';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00110110/){       #00110110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '42';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'BD';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00110111/){       #00110111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '43';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'BC';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00111000/){       #00111000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '73';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '8C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00111001/){       #00111001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '72';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '8D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00111010/){       #00111010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '62';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '9D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00111011/){       #00111011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '63';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '9C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00111100/){       #00111100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '60';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '9F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00111101/){       #00111101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '61';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '9E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00111110/){       #00111110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '71';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '8E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/00111111/){       #00111111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '70';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '8F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
}

###############################################################
#************** HSXOR data piars for data word  40-5F*********
###############################################################


sub p_xor_data_alias_3 {
    
    
    if ($data_sequence =~/01000000/){       #01000000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '7F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '80';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01000001/){       #01000001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '7E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '81';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01000010/){       #01000010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '6E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '91';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01000011/){       #01000011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '6F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '90';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01000100/){       #01000100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '6C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '93';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01000101/){       #01000101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '6D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '92';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01000110/){       #01000110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '7D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '82';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01000111/){       #01000111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '7C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '83';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01001000/){       #01001000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '4C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'B3';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01001001/){       #01001001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '4D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'B2';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01001010/){       #01001010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '5D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'A2';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01001011/){       #01001011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '5C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'A3';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01001100/){       #01001100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '5F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'A0';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01001101/){       #01001101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '5E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'A1';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01001110/){       #01001110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '4E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'B1';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01001111/){       #01001111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '4F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'B0';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01010000/){       #01010000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '48';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'B7';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01010001/){       #01010001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '49';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'B6';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01010010/){       #01010010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '59';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'A6';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01010011/){       #01010011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '58';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'A7';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01010100/){       #01010100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '5B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'A4';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01010101/){       #01010101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '5A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'A5';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01010110/){       #01010110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '4A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'B5';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01010111/){       #01010111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '4B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'B4';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01011000/){       #01011000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '7B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '84';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01011001/){       #01011001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '7A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '85';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01011010/){       #01011010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '6A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '95';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01011011/){       #01011011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '6B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '94';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01011100/){       #01011100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '68';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '97';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01011101/){       #01011101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '69';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '96';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01011110/){       #01011110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '79';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '86';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01011111/){       #01011111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '78';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '87';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
} ### p_xor_3


##############################################################
#************** HSXOR data pairs for data word  60-7F*********
##############################################################


sub p_xor_data_alias_4 {
    
    
    if ($data_sequence =~/01100000/){       #01100000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '08';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'F7';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01100001/){       #01100001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '09';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'F6';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01100010/){       #01100010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '19';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'E6';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01100011/){       #01100011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '18';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'E7';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01100100/){       #01100100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '1B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'E4';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01100101/){       #01100101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '1A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'E5';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01100110/){       #01100110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '0A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'F5';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01100111/){       #01100111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '0B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'F4';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01101000/){       #01101000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '3B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'C4';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01101001/){       #01101001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '3A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'C5';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01101010/){       #01101010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '2A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'D5';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01101011/){       #01101011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '2B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'D4';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01101100/){       #01101100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '28';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'D7';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01101101/){       #01101101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '29';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'D6';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01101110/){       #01101110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '39';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'C6';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01101111/){       #01101111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '38';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'C7';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/01110000/){       #01110000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '3F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'C0';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      } }
	$target=$_[1];
    $target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
    
    if ($data_sequence =~/01110001/){       #01110001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '3E';
	    printf FILE_out "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'C1';
		  printf FILE_out "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01110010/){       #01110010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '2E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'D1';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01110011/){       #01110011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '2F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'D0';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/01110100/){       #01110100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '2C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'D3';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01110101/){       #01110101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '2D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'D2';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01110110/){       #01110110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '3D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'C2';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01110111/){       #01110111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '3C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'C3';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01111000/){       #01111000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '0C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'F3';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01111001/){       #01111001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '0D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'F2';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01111010/){       #01111010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '1D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'E2';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01111011/){       #01111011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '1C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'E3';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01111100/){       #01111100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '1F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'E0';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01111101/){       #01111101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '1E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'E1';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01111110/){       #01111110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '0E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'F1';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01111111/){       #01111111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '0F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'F0';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
}

##############################################################
#************** HSXOR data pairs for data word 80-9F *********
##############################################################
sub p_xor_data_alias_5 {
    if ($data_sequence =~ /10000000/) {       #10000000
	if ($entry[$_[0]] == 0) {
	    $enV_alias_char = 'FF';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]] = 1;
	} else {
            $enV_alias_char = '00';
            printf OUT_FILE "$enV_alias_char";
            $alias_found++;
            $entry[$_[0]] = 0;
        }
	$target      = $_[1];
	$target_pair = $_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_ = $pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} = $pinlist{$enV_alias_char} . '+';
		$pinlist{$enV_alias_char} = $pinlist{$enV_alias_char} . $target;
		$pinlistpair{$enV_alias_char} = $pinlistpair{$enV_alias_char} . '+';
		$pinlistpair{$enV_alias_char} = $pinlistpair{$enV_alias_char} . $target_pair;
            }
	}
	else {
	    $pinlist{$enV_alias_char}     = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
    }
    
    if ($data_sequence =~ /10000001/) {       #10000001
	if ($entry[$_[0]] == 0){
	    $enV_alias_char = 'FE';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]] = 0;
	} else {
            $enV_alias_char = '01';
            printf OUT_FILE "$enV_alias_char";
            $alias_found++;
            $entry[$_[0]] = 1;
        }
	$target      = $_[1];
	$target_pair = $_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_ = $pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} = $pinlist{$enV_alias_char} . '+';
		$pinlist{$enV_alias_char} = $pinlist{$enV_alias_char} . $target;
		$pinlistpair{$enV_alias_char} = $pinlistpair{$enV_alias_char} . '+';
		$pinlistpair{$enV_alias_char} = $pinlistpair{$enV_alias_char} . $target_pair;
            }
	}
	else {
	    $pinlist{$enV_alias_char}     = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
    }
    
    if ($data_sequence =~/10000010/){       #10000010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'EE';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '11';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    if ($data_sequence =~/10000011/){       #10000011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'EF';
	    printf FILE_out "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '10';
		  printf FILE_out "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10000100/){       #10000100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'EC';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]=0 ;
	    
	}
	else {    $enV_alias_char = '13';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10000101/){       #10000101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'ED';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '12';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/10000110/){       #10000110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'FD';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '02';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10000111/){       #10000111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'FC';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '03';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10001000/){       #10001000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'CC';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '33';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10001001/){       #10001001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'CD';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '32';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10001010/){       #10001010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'DD';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '22';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10001011/){       #10001011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'DC';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '23';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10001100/){       #10001100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'DF';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '20';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10001101/){       #10001101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'DE';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '21';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10001110/){       #10001110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'CE';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '31';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10001111/){       #10001111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'CF';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '30';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10010000/){       #10010000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C8';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '37';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10010001/){       #10010001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C9';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '36';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10010010/){       #10010010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D9';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '26';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10010011/){       #10010011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D8';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '27';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10010100/){       #10010100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'DB';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '24';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10010101/){       #10010101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'DA';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '25';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/10010110/){       #10010110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'CA';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '35';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10010111/){       #10010111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'CB';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '34';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10011000/){       #10011000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'FB';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '04';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10011001/){       #10011001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'FA';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '05';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10011010/){       #10011010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'EA';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '15';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10011011/){       #10011011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'ED';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '14';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10011100/){       #10011100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E8';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '17';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10011101/){       #10011101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E9';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '16';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10011110/){       #10011110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F9';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '06';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10011111/){       #10011111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F8';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '07';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
}

##############################################################
#************** HSXOR data pairs for data word  A0-BF*********
##############################################################

sub p_xor_data_alias_6 {
    
    if ($data_sequence =~/10100000/){       #10100000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '88';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '77';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10100001/){       #10100001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '89';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '76';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10100010/){       #10100010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '99';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '66';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10100011/){       #10100011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '98';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '67';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10100100/){       #10100100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '9B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '64';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10100101/){       #10100101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '9A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '65';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10100110/){       #10100110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '8A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '75';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10100111/){       #10100111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '8B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '74';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10101000/){       #10101000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'BB';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '44';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10101001/){       #10101001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'BA';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '45';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10101010/){       #10101010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'AA';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '55';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10101011/){       #10101011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'AB';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '54';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/10101100/){       #10101100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A8';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '57';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10101101/){       #10101101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A9';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '56';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10101110/){       #10101110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B9';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '46';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10101111/){       #10101111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B8';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '47';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10110000/){       #10110000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'BF';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '40';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10110001/){       #10110001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'BE';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '41';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/10110010/){       #10110010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'AE';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '51';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10110011/){       #10110011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'AF';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '50';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10110100/){       #10110100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'AC';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '53';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10110101/){       #10110101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'AD';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '52';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10110110/){       #10110110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'BD';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '42';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10110111/){       #10110111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'BC';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '43';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10111000/){       #10111000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '8C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '73';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10111001/){       #10111001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '8D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '72';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10111010/){       #10111010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '9D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '62';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10111011/){       #10111011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '9C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '63';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10111100/){       #10111100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '9F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '60';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10111101/){       #10111101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '9E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '61';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10111110/){       #10111110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '8E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '71';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/10111111/){       #10111111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '8F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '70';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
}

###############################################################
#************** HSXOR data pairs for data word  C0-DF*********
###############################################################


sub p_xor_data_alias_7 {
    
    
    if ($data_sequence =~/11000000/){       #11000000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '80';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '7F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11000001/){       #11000001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '81';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '7E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11000010/){       #11000010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '91';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '6E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11000011/){       #11000011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '90';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '6F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11000100/){       #11000100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '93';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '6C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11000101/){       #11000101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '92';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '6D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11000110/){       #11000110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '82';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '7D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11000111/){       #11000111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '83';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '7C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11001000/){       #11001000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B3';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '4C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11001001/){       #11001001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B2';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '4D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11001010/){       #11001010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A2';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '5D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11001011/){       #11001011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A3';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '5C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11001100/){       #11001100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A0';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '5F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11001101/){       #11001101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A1';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '5E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11001110/){       #11001110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B1';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '4E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11001111/) {       #11001111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B0';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '4F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11010000/){       #11010000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B7';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '48';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11010001/){       #11010001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B6';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '49';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11010010/){       #11010010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A6';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '59';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11010011/){       #11010011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A7';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '58';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11010100/){       #11010100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A4';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '5B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11010101/){       #11010101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A5';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '5A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11010110/){       #11010110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B5';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '4A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11010111/){       #11010111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B4';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '4B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11011000/){       #11011000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '84';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '7B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11011001/){       #11011001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '85';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '7A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11011010/){       #11011010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '95';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '6A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11011011/){       #11011011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '94';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '6B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11011100/){       #11011100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '97';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '68';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11011101/){       #11011101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '96';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '69';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/01011110/){       #01011110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '86';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '79';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11011111/){       #11011111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '87';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '78';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
}

#################################################################
#************** HSXOR data pairs for data word  E0-FF*********
#################################################################


sub p_xor_data_alias_8 {
    
    
    if ($data_sequence =~/11100000/){       #11100000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F7';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '08';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11100001/){       #11100001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F6';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '09';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11100010/){       #11100010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E6';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '19';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11100011/){       #11100011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E7';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '18';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11100100/){       #11100100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E4';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '1B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11100101/){       #11100101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E5';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '1A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11100110/){       #11100110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F5';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '0A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11100111/){       #11100111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F4';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '0B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11101000/){       #11101000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C4';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '3B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11101001/){       #11101001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C5';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '3A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11101010/){       #11101010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D5';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '2A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11101011/){       #11101011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D4';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '2B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11101100/){       #11101100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D7';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '28';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11101101/){       #11101101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D6';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '29';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11101110/){       #11101110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C6';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '39';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11101111/){       #11101111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C7';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '38';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/11110000/){       #11110000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C0';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '3F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      } 
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
    }
    
    if ($data_sequence =~/11110001/){       #11110001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C1';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '3E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11110010/){       #11110010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D1';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '2E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	
    }
    
    if ($data_sequence =~/11110011/){       #11110011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D0';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '2F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/11110100/){       #11110100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D3';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '2C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11110101/){       #11110101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D2';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '2D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11110110/){       #11110110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C2';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '3D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11110111/){       #11110111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C3';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '3C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11111000/){       #11111000
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F3';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '0C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11111001/){       #11111001
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F2';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '0D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11111010/){       #11111010
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E2';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '1D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11111011/){       #11111011
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E3';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '1C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11111100/){       #11111100
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E0';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '1F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11111101/){       #11111101
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E1';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '1E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11111110/){       #11111110
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F1';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '0E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/11111111/){       #11111111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F0';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '0F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$data_seq{$enV_alias_char} = $data_sequence;
	if (defined($pinlist{$enV_alias_char})) {
	    $_=$pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $pinlist{$enV_alias_char} = $target;
	    $pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
} #$p_xor_data8


####################################################################
#    Subroutine to create meta characters in output pattern file   #
#            Bits 00000000 - 00011111                              #
####################################################################

sub p_xor_stb_alias_1 {


 if ($data_sequence =~/xxxxxxxxx/)  {       #xxxxxxxx
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'xx';
	    printf  OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	}
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
		    
    }

 if ($data_sequence =~/XXXXXXXXX/)  {       #XXXXXXXX
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'XX';
	    printf  OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	}		
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    
    }

    if ($data_sequence =~/llllllll/)  {       #llllllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '00';
	    printf  OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'FF';
		  printf FILE_out "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }

		    

    if ($data_sequence =~/lllllllh/){       #lllllllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '01';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'FE';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}

    }
		    
    if ($data_sequence =~/llllllhl/){       #llllllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '11';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'EE';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llllllhh/){       #llllllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'h0';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'EF';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllllhll/){       #lllllhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '13';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'EC';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllllhlh/){       #lllllhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '12';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'ED';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/lllllhhl/){       #lllllhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '02';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'FD';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllllhhh/){       #lllllhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '03';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'FC';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llllhlll/){       #llllhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '33';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'CC';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llllhllh/){       #llllhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '32';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'CD';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llllhlhl/){       #llllhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '22';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'DD';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llllhlh1/){       #llllhlh1
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '23';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'DC';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llllhhll/){       #llllhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '20';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'DF';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llllhhlh/){       #llllhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '21';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'DE';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llllhhhl/){       #llllhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '31';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'CE';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llllhhhh/){       #llll1111
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '30';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'CF';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhllll/){       #lllhllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '37';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'C8';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhlllh/){       #lllhlllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '36';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'C9';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhllhl/){       #lllhllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '26';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'D9';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhllhh/){       #lllhllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '27';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'D8';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhlhll/){       #lllhlhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '24';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'DB';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhlhlh/){       #lllhlhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '25';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'DA';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/lllhlhhl/){       #lllhlhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '35';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'CA';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhlhhh/){       #lllhlhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '34';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'CB';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhhlll/){       #lllhhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '04';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'FB';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhhllh/){       #lllhhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '05';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'FA';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhhlhl/){       #lllhhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '15';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'EA';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhhlhh/){       #lllhhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '14';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'ED';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhhhll/){       #lllhhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '17';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'E8';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhhhlh/){       #lllhhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '16';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'E9';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhhhhl/){       #lllhhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '06';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'F9';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lllhhhhh/){       #lllhhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '07';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'F8';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }

}    
    

###########################################################################
#
#                       Data bit xor pairs - 20-3F
#
###########################################################################



sub p_xor_stb_alias_2 {
    
    if ($data_sequence =~/llhlllll/){       #llhlllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '77';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '88';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhllllh/){       #llhllllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '76';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '89';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhlllhl/){       #llhlllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '66';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '99';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhlllhh/){       #llhlllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '67';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '98';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhllhll/){       #llhllhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '64';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '9B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhllhlh/){       #llhllhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '65';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '9A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhllhhl/){       #llhllhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '75';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '8A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhllhhh/){       #llhllhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '74';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '8B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhlhlll/){       #llhlhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '44';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'BB';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhlhllh/){       #llhlhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '45';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'BA';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhlhlhl/){       #llhlhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '55';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'AA';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhlhlhh/){       #llhlhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '54';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'AB';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/llhlhhll/){       #llhlhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '57';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'A8';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhlhhlh/){       #llhlhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '56';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'A9';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhlhhhl/){       #llhlhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '46';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'B9';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhlhhhh/){       #llhlhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '47';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'B8';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhllll/){       #llhhllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '40';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'BF';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhlllh/){       #llhhlllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '41';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'BE';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/llhhllhl/){       #llhhllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '51';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'AE';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhllhh/){       #llhhllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '50';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'AF';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhlhll/){       #llhhlhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '53';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'AC';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhlhlh/){       #llhhlhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '52';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'AD';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhlhhl/){       #llhhlhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '42';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'BD';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhlhhh/){       #llhhlhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '43';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'BC';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhhlll/){       #llhhhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '73';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '8C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhhllh/){       #llhhhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '72';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '8D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhhlhl/){       #llhhhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '62';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '9D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhhlhh/){       #llhhhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '63';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '9C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhhhll/){       #llhhhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '60';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '9F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhhhlh/){       #llhhhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '61';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '9E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhhhhl/){       #llhhhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '71';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '8E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/llhhhhhh/){       #llhhhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '70';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '8F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
}

###############################################################
#************** HSXOR data pairs for data word  40-5F*********
###############################################################


sub p_xor_stb_alias_3 {
    
    
    if ($data_sequence =~/lhllllll/){       #lhllllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '7F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '80';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlllllh/){       #lhlllllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '7E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '81';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhllllhl/){       #lhllllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '6E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '91';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhllllhh/){       #lhllllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '6F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '90';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlllhll/){       #lhlllhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '6C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '93';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlllhlh/){       #lhlllhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '6D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '92';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlllhhl/){       #lhlllhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '7D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '82';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlllhhh/){       #lhlllhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '7C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '83';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhllhlll/){       #lhllhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '4C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'B3';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhllhllh/){       #lhllhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '4D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'B2';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhllhlhl/){       #lhllhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '5D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'A2';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhllhlhh/){       #lhllhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '5C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'A3';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhllhhll/){       #lhllhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '5F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'A0';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhllhhlh/){       #lhllhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '5E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'A1';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhllhhhl/){       #lhllhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '4E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'B1';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhllhhhh/){       #lhllhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '4F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'B0';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhllll/){       #lhlhllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '48';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'B7';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhlllh/){       #lhlhlllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '49';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'B6';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhllhl/){       #lhlhllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '59';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'A6';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhllhh/){       #lhlhllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '58';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'A7';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhlhll/){       #lhlhlhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '5B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'A4';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhlhlh/){       #lhlhlhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '5A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'A5';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhlhhl/){       #lhlhlhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '4A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'B5';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhlhhh/){       #lhlhlhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '4B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'B4';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhhlll/){       #lhlhhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '7B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '84';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhhllh/){       #lhlhhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '7A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '85';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhhlhl/){       #lhlhhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '6A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '95';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhhlhh/){       #lhlhhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '6B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '94';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhhhll/){       #lhlhhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '68';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '97';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhhhlh/){       #lhlhhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '69';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '96';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhhhhl/){       #lhlhhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '79';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '86';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhhhhh/){       #lhlhhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '78';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '87';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
} ### p_xor_3


##############################################################
#************** HSXOR data pairs for data word  60-7F*********
##############################################################


sub p_xor_stb_alias_4 {
    
    
    if ($data_sequence =~/lhhlllll/){       #lhhlllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '08';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'F7';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhllllh/){       #lhhllllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '09';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'F6';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhlllhl/){       #lhhlllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '19';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'E6';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhlllhh/){       #lhhlllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '18';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'E7';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhllhll/){       #lhhllhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '1B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'E4';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhllhlh/){       #lhhllhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '1A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'E5';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhllhhl/){       #lhhllhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '0A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'F5';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhllhhh/){       #lhhllhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '0B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'F4';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhlhlll/){       #lhhlhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '3B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'C4';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhlhllh/){       #lhhlhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '3A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'C5';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhlhlhl/){       #lhhlhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '2A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'D5';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhlhlhh/){       #lhhlhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '2B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'D4';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhlhhll/){       #lhhlhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '28';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'D7';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhlhhlh/){       #lhhlhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '29';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'D6';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhlhhhl/){       #lhhlhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '39';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'C6';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhlhhhh/){       #lhhlhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '38';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'C7';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/lhhhllll/){       #lhhhllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '3F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'C0';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      } }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
    
    if ($data_sequence =~/lhhhlllh/){       #lhhhlllh
	if ($entry[$n]==0){
	    $enV_alias_char = '3E';
	    printf FILE_out "$enV_alias_char";
	    $alias_found++;
	    $entry[$n]= 0;
	    
	}
	else {    $enV_alias_char = 'C1';
		  printf FILE_out "$enV_alias_char";
		  $alias_found++;
		  $entry[$n]=1;
	      }
	
    }
    
    if ($data_sequence =~/lhhhllhl/){       #lhhhllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '2E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'D1';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhhllhh/){       #lhhhllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '2F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'D0';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/lhhhlhll/){       #lhhhlhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '2C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'D3';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhhlhlh/){       #lhhhlhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '2D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'D2';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhhlhhl/){       #lhhhlhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '3D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'C2';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhhlhhh/){       #lhhhlhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '3C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'C3';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhhhlll/){       #lhhhhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '0C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'F3';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhhhllh/){       #lhhhhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '0D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'F2';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhhhlhl/){       #lhhhhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '1D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'E2';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhhhlhh/){       #lhhhhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '1C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'E3';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhhhhll/){       #lhhhhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '1F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'E0';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhhhhlh/){       #lhhhhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '1E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'E1';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhhhhhl/){       #lhhhhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '0E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = 'F1';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhhhhhhh/){       #lhhhhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '0F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = 'F0';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
}

##############################################################
#************** HSXOR data pairs for data word  80-9F*********
##############################################################


sub p_xor_stb_alias_5 {
    
    
    if ($data_sequence =~/hlllllll/){       #hlllllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'FF';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '00';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllllllh/){       #hllllllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'FE';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '01';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlllllhl/){       #hlllllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'EE';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '11';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    if ($data_sequence =~/hlllllhh/){       #hlllllhh
	if ($entry[$n]==0){
	    $enV_alias_char = 'EF';
	    printf FILE_out "$enV_alias_char";
	    $alias_found++;
	    $entry[$n]= 1;
	    
	}
	else {    $enV_alias_char = '10';
		  printf FILE_out "$enV_alias_char";
		  $alias_found++;
		  $entry[$n]=0;
	      }
	
    }
    
    if ($data_sequence =~/hllllhll/){       #hllllhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'EC';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]=0 ;
	    
	}
	else {    $enV_alias_char = '13';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllllhlh/){       #hllllhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'ED';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '12';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/hllllhhl/){       #hllllhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'FD';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '02';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllllhhh/){       #hllllhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'FC';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '03';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlllhlll/){       #hlllhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'CC';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '33';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlllhllh/){       #hlllhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'CD';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '32';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlllhlhl/){       #hlllhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'DD';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '22';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlllhlhh/){       #hlllhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'DC';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '23';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlllhhll/){       #hlllhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'DF';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '20';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlllhhlh/){       #hlllhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'DE';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '21';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlllhhhl/){       #hlllhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'CE';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '31';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlllhhhh/){       #hlllhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'CF';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '30';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhllll/){       #hllhllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C8';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '37';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhlllh/){       #hllhlllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C9';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '36';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhllhl/){       #hllhllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D9';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '26';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhllhh/){       #hllhllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D8';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '27';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhlhll/){       #hllhlhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'DB';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '24';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhlhlh/){       #hllhlhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'DA';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '25';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/hllhlhhl/){       #hllhlhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'CA';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '35';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhlhhh/){       #hllhlhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'CB';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '34';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhhlll/){       #hllhhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'FB';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '04';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhhllh/){       #hllhhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'FA';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '05';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhhlhl/){       #hllhhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'EA';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '15';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhhlhh/){       #hllhhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'ED';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '14';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhhhll/){       #hllhhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E8';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '17';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhhhlh/){       #hllhhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E9';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '16';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhhhhl/){       #hllhhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F9';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '06';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hllhhhhh/){       #hllhhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F8';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '07';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
}

##############################################################
#************** HSXOR data pairs for data word  A0-BF*********
##############################################################

sub p_xor_stb_alias_6 {
    
    if ($data_sequence =~/hlhlllll/){       #hlhlllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '88';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '77';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhllllh/){       #hlhllllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '89';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '76';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhlllhl/){       #hlhlllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '99';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '66';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhlllhh/){       #hlhlllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '98';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '67';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhllhll/){       #hlhllhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '9B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '64';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhllhlh/){       #hlhllhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '9A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '65';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhllhhl/){       #hlhllhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '8A';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '75';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhllhhh/){       #hlhllhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '8B';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '74';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhlhlll/){       #hlhlhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'BB';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '44';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhlhllh/){       #hlhlhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'BA';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '45';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhlhlhl/){       #hlhlhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'AA';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '55';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhlhlhh/){       #hlhlhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'AB';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '54';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/hlhlhhll/){       #hlhlhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A8';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '57';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhlhhlh/){       #hlhlhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A9';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '56';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhlhhhl/){       #hlhlhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B9';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '46';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhlhhhh/){       #hlhlhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B8';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '47';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhllll/){       #hlhhllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'BF';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '40';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhlllh/){       #hlhhlllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'BE';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '41';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/hlhhllhl/){       #hlhhllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'AE';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '51';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhllhh/){       #hlhhllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'AF';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '50';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhlhll/){       #hlhhlhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'AC';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '53';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhlhlh/){       #hlhhlhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'AD';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '52';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhlhhl/){       #hlhhlhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'BD';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '42';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhlhhh/){       #hlhhlhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'BC';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '43';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhhlll/){       #hlhhhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '8C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '73';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhhllh/){       #hlhhhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '8D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '72';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhhlhl/){       #hlhhhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '9D';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '62';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhhlhh/){       #hlhhhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '9C';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '63';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhhhll/){       #hlhhhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '9F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '60';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhhhlh/){       #hlhhhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '9E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '61';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhhhhl/){       #hlhhhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '8E';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '71';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hlhhhhhh/){       #hlhhhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '8F';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '70';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
}

###############################################################
#************** HSXOR data pairs for data word  C0-DF*********
###############################################################


sub p_xor_stb_alias_7 {
    
    
    if ($data_sequence =~/hhllllll/){       #hhllllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '80';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '7F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlllllh/){       #hhlllllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '81';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '7E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhllllhl/){       #hhllllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '91';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '6E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhllllhh/){       #hhllllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '90';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '6F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlllhll/){       #hhlllhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '93';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '6C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlllhlh/){       #hhlllhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '92';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '6D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlllhhl/){       #hhlllhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '82';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '7D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlllhhh/){       #hhlllhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '83';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '7C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhllhlll/){       #hhllhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B3';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '4C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhllhllh/){       #hhllhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B2';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '4D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhllhlhl/){       #hhllhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A2';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '5D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhllhlhh/){       #hhllhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A3';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '5C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhllhhll/){       #hhllhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A0';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '5F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhllhhlh/){       #hhllhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A1';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '5E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhllhhhl/){       #hhllhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B1';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '4E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhllhhhh/) {       #hhllhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B0';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '4F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhllll/){       #hhlhllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B7';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '48';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhlllh/){       #hhlhlllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B6';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '49';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhllhl/){       #hhlhllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A6';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '59';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhllhh/){       #hhlhllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A7';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '58';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhlhll/){       #hhlhlhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A4';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '5B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhlhlh/){       #hhlhlhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'A5';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '5A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhlhhl/){       #hhlhlhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B5';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '4A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhlhhh/){       #hhlhlhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'B4';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '4B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    

    if ($data_sequence =~/hhlhhlll/){       #hhlhhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '84';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '7B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhhllh/){       #hhlhhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '85';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '7A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhhlhl/){       #hhlhhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '95';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '6A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhhlhh/){       #hhlhhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '94';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '6B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhhhll/){       #hhlhhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '97';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '68';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhhhlh/){       #hhlhhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '96';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '69';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/lhlhhhhl/){       #lhlhhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '86';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '79';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhlhhhhh/){       #hhlhhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = '87';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '78';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
}

#################################################################
#************** HSXOR data pairs for data word  E0-FF*********
#################################################################


sub p_xor_stb_alias_8 {
    
    
    if ($data_sequence =~/hhhlllll/){       #hhhlllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F7';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '08';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhllllh/){       #hhhllllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F6';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '09';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhlllhl/){       #hhhlllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E6';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '19';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhlllhh/){       #hhhlllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E7';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '18';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhllhll/){       #hhhllhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E4';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '1B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhllhlh/){       #hhhllhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E5';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '1A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhllhhl/){       #hhhllhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F5';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '0A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhllhhh/){       #hhhllhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F4';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '0B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhlhlll/){       #hhhlhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C4';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '3B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhlhllh/){       #hhhlhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C5';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '3A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhlhlhl/){       #hhhlhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D5';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '2A';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhlhlhh/){       #hhhlhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D4';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '2B';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhlhhll/){       #hhhlhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D7';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '28';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhlhhlh/){       #hhhlhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D6';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '29';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhlhhhl/){       #hhhlhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C6';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '39';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhlhhhh/){       #hhhlhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C7';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '38';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/hhhhllll/){       #hhhhllll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C0';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '3F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      } 
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
    }
    
    if ($data_sequence =~/hhhhlllh/){       #hhhhlllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C1';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '3E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhhllhl/){       #hhhhllhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D1';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '2E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhhllhh/){       #hhhhllhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D0';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '2F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    
    if ($data_sequence =~/hhhhlhll/){       #hhhhlhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D3';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '2C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhhlhlh/){       #hhhhlhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'D2';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '2D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhhlhhl/){       #hhhhlhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C2';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '3D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhhlhhh/){       #hhhhlhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'C3';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '3C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhhhlll/){       #hhhhhlll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F3';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '0C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhhhllh/){       #hhhhhllh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F2';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '0D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhhhlhl/){       #hhhhhlhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E2';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '1D';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhhhlhh/){       #hhhhhlhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E3';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '1C';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhhhhll/){       #hhhhhhll
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E0';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '1F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhhhhlh/){       #hhhhhhlh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'E1';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '1E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhhhhhl/){       #hhhhhhhl
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F1';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 1;
	    
	}
	else {    $enV_alias_char = '0E';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=0;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
    if ($data_sequence =~/hhhhhhhh/){       #hhhhhhhh
	if ($entry[$_[0]]==0){
	    $enV_alias_char = 'F0';
	    printf OUT_FILE "$enV_alias_char";
	    $alias_found++;
	    $entry[$_[0]]= 0;
	    
	}
	else {    $enV_alias_char = '0F';
		  printf OUT_FILE "$enV_alias_char";
		  $alias_found++;
		  $entry[$_[0]]=1;
	      }
	$target=$_[1];
	$target_pair=$_[2];
	$stb_data_seq{$enV_alias_char} = $data_sequence;
	if (defined($stb_pinlist{$enV_alias_char})) {
	    $_=$stb_pinlist{$enV_alias_char};
	    if (m/$target/) {}
	    else {  
		$stb_pinlist{$enV_alias_char} =$pinlist{$enV_alias_char}.'+';
		$stb_pinlist{$enV_alias_char}= $pinlist{$enV_alias_char}.$target;
		$stb_pinlistpair{$enV_alias_char} =$pinlistpair{$enV_alias_char}.'+';
		$stb_pinlistpair{$enV_alias_char}= $pinlistpair{$enV_alias_char}.$target_pair;
		}
	}
	else {
	    $stb_pinlist{$enV_alias_char} = $target;
	    $stb_pinlistpair{$enV_alias_char} = $target_pair;
	}
	
    }
    
} #$p_xor_7
