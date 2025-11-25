#static char *SCCS = "@(#) 3/1/94 8.2 pin_list.pl LTX";
# -------------------------------------------------------------------------
# File name: pin_list.pl
# Main program module: ev_bridge.pl
# Purpose:   Process the PIN_LIST data, creating PinType and AdapterBoard objects.
# History:
#   93/09/03  -WMK-  Moved do_PIN_LIST from ev_bridge.pl to pin_list.pl;
#                    Added tr_link processing, reading PIN_PARAMETERS from
#                    .lpv files.
#   94/03/01  -WMK-  If TR_LINK pins are used without default, then suppress
#                    erroneous error message.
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

# -------------------------------------------------------------------------
sub do_PIN_LIST {
local ($pin_rec, @pin_recs, $pin_name, $tester_chn, $pin_ppid, $pin_function,
       $pin_type, $pin_types, @records, $num_pins, $xy_size,
       $x, $y, $pin_index);

    # If TR_LINKs are used, then read link files
    ($pin_list_data =~ s/(\s*tr_link\s*=|\s*tr_link)//ig) && (print "\nUsing TR_LINKs in PIN_LIST.\n") &&
        ($TR_LINKs = 1) && (&read_lpv_files);

	# Clean up the data
	$pin_list_data =~ s/=\s*,/,__,/g;                       # Place key word for blank pin numbers
	$pin_list_data =~ s/,\s*,/,__,/g;                       # Place key work for blank ppids
	$pin_list_data =~ s/=/,/g;                              # Replace all '=' with ','
	$pin_list_data =~ s/\n//g;                              # Delete all new lines characters
	$pin_list_data =~ s/\s*//g;                             # Delete all spaces
#    print "\n*** PIN LIST ***\n", $pin_list_data, "\n";
	
    # Create pin records
	@pin_recs = split (/;/, $pin_list_data);
	foreach $pin_rec (@pin_recs) {
		$pin_rec =~ s/(.*)/\U$1/;	                        # Map to upper case
#        print $pin_rec, "\n";
		$num_pins++;
	    ($pin_name, $tester_chn, $pin_ppid, $pin_function) = split (/,/, $pin_rec);
		($pin_name eq '') && print "ERROR: Pin Name is blank on channel '$tester_chn'.\n";
		($pin_ppid eq '__') && ($pin_ppid = '');
		($pin_function eq '') && ($pin_function = 'B') &&
		    print "WARNING: Pin function undefined for pin '$pin_name'. Defaulting to 'B'.\n";
	    while ((length ($pin_ppid) < 3) && ($pin_ppid ne '')) { $pin_ppid =~ s/^/0/; }      # Pad with 0's to allow sort
		if ($pin_function =~ /(PS\d|GND|PL|PLPS\d)/i) {
			$tester_chn = $pin_function;
			$pin_function = 'P';
		}
		$pin_types{$pin_function}++;
		($tester_chn eq '__') && (!($TR_LINKs)) &&
		    (print "ERROR: Tester channel undefined for pin '$pin_name'.\n") &&
		    ($tester_chn = 0);
	    push (@records, "$pin_ppid:$pin_name:$tester_chn:$pin_function");
	}
#    foreach $record (@records) { print $record, "\n"; }

	if ($cmd_opt{'eva'}) {
		$xy_size = int(sqrt($num_pins));
#        print "Num pins: ", $num_pins, "   xy_size: ", $xy_size, "\n";
		@records = sort (@records);                         # Sort by $pin_ppid, first element in @records

		print "\nPin List: ", scalar(@records), " pins\n";
        foreach $record (@records) { $record =~ /:([^:]*):/; print $1, ', '; } print "\n";

        if ($TR_LINKs) {
            # Create Adapterboard and Pin objects for each adapterboard name
            foreach $adapterboard_name (@adapterboard_name) {
                print EVA 'AdapterBoard ', $adapterboard_name, " \{\n";
                $pin_index = 0;
                foreach $record (@records) {
                    $x = ($pin_index % $xy_size)*120 + 120;
                    $y = int($pin_index / $xy_size)*120 + 120;
                    ($pin_ppid, $pin_name, $tester_chn, $pin_type) = split (/:/, $record);
                    print EVA "\tPin \{ Name = ", $pin_name, "; ";
                    if ((!($tester_chn =~ /(PS\d|GND|PL|PLPS\d)/i)) &&          # If not a PS1/GND/(etc) or a static pin,
                        ($pa_table{$pin_name, $adapterboard_name} ne '')) {     #   get the $tester_chn from the aa $pa_table
                        $tester_chn = $pa_table{$pin_name, $adapterboard_name};
                    }
                    print EVA "TesterCh = ", $tester_chn, "; ";
                    print EVA "Ppid = \"", $pin_ppid, "\"; ";
                    print EVA "XCoord = (", $x, ",", $y, "); ";
                    print EVA "Shape = 16; ";
                    print EVA "PinType = Type_", $pin_type, "; ";
                    print EVA "\}\n";
                    $pin_index++;
                }
                print EVA "\}\n";
            }
            $adapterboard_name = @adapterboard_name[0];     # Set $adapterboard_name to be the first map for the TestProg object
        } else {
            $adapterboard_name = 'ADAPTER_BOARD';
            ($symbol_table{$adapterboard_name}++) && print "ERROR: Symbol '$adapterboard_name' is used multiple times\n";
            print EVA 'AdapterBoard ', $adapterboard_name, " \{\n";
            foreach $record (@records) {
            	$x = ($pin_index % $xy_size)*120 + 120;
            	$y = int($pin_index / $xy_size)*120 + 120;
            	($pin_ppid, $pin_name, $tester_chn, $pin_type) = split (/:/, $record);
            	print EVA "\tPin \{ Name = ", $pin_name, "; ";
            	if (!($tester_chn =~ /__def__/)) { print EVA "TesterCh = ", $tester_chn, "; "; }    # ??
            	print EVA "Ppid = \"", $pin_ppid, "\"; ";
            	print EVA "XCoord = (", $x, ",", $y, "); ";
            	print EVA "Shape = 16; ";
            	print EVA "PinType = Type_", $pin_type, "; ";
            	print EVA "\}\n";
            	$pin_index++;
            }
            print EVA "\}\n";
        }
        &write_PinType_objects;
    }
}
# -------------------------------------------------------------------------
# -------------------------------------------------------------------------
sub read_lpv_files {
    $/ = "__!!__";                                          # read entire .lpv file
    $* = 1;                                                 # enable multi line matching
    $; = '.';                                               # Set associative array subscript separator to '.'
    foreach $lpv_file (@lpv_files) {
        print "\nProcessing the LPV File: $lpv_file\n";
        open (LPV_FILE, $lpv_file) || die "couldn't open source file: $lpv_file \n";
        $lpv_buffer = <LPV_FILE>;

        $lpv_buffer =~ s/\(\*/{/g;                          # change (*comments*) into {comments}
        $lpv_buffer =~ s/\*\)/}/g;                                     
        $lpv_buffer =~ s/\{[^\}]*\}//g;                     # Delete all comments
        $lpv_buffer =~ s/^\s*\n//g;                         # Remove all blank lines
        $lpv_buffer =~ s/\s*//g;                            # Remove all white space	
        $lpv_buffer =~ s/\t/ /g;                            # Change all tabs to a single space
        $lpv_buffer =~ s/\n/\t/g;                           # Temporarily change new lines to tabs, to allow search to work
        $lpv_buffer =~ s/^PIN_PARAMETERS//i;                # Kill the first PIN_PARAMETERS keyword for subsequent split

        @pin_parameters_section = split (/PIN_PARAMETERS/i, $lpv_buffer);   # Separate pin_parameters sections
        foreach $pps (@pin_parameters_section) {
            &process_Pin_Parameters;
        }
        close (LPV_FILE);
    }
#
#    print "\n.lpv Summary:";
#    $cur_pin = '';
#    foreach $pin_name (sort(keys %pa_table)) {
#        ($pin, $adapt) = split (/\./, $pin_name);
#        if ($cur_pin ne $pin) {
#            print "$msg\n";
#            $msg = ($cur_pin = $pin) . ('-' x (15-length($pin)));
#        }
#        $msg = $msg . "\t" . $pa_table{$pin_name};
#    }
#    print "$msg\n";
#
#    for (10,9,8,7,6,5,4,3,2,1,'BOOM!') { print $_, "\n"; sleep(1); }
}
# -------------------------------------------------------------------------
# -------------------------------------------------------------------------
sub process_Pin_Parameters {
    $adapterboard_name =~ s/\s*//;                          # Remove all white space	
    ($pps =~ s/^(\w+);//) && ($adapterboard_name = $1);     # Extract Adapterboard name

    print "PIN_PARAMETERS (.lpv) -> AdapterBoard (.eva) = $adapterboard_name\n";
#    print $pps, "\n\n";

    push (@adapterboard_name, "$adapterboard_name");
    @pin_assignment = split (/;/, $pps);                    # Separate pin assignments
    foreach $pa (@pin_assignment) {
#        print $pa, "\n";
        ($pin_name, $tester_chn) = split (/=/, $pa);        # Separate each pin assignment to pin_name and tester channel
        $pin_name =~ s/(.*)/\U$1/;                          # Make each pin_name upper case
        $pa_table{$pin_name, $adapterboard_name} = $tester_chn;     # Store tester_chn in aa %pa_table 
    }                                                               #   by pin_name and adapterboard name
}
# -------------------------------------------------------------------------
# -------------------------------------------------------------------------
sub write_PinType_objects {
    # Create the PinType objects
    foreach $key (keys (%pin_types)) {
        ($symbol_table{$key}++) && print "ERROR: Pin Type Symbol '$key' is used multiple times\n";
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
        } else {
            print EVA "\tMux = False;\n";
        }
        print EVA "}\n";
    }
}
# -------------------------------------------------------------------------
$result = 1;            # Return flag for require()
