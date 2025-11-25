#static char *SCCS = "@(#) 2/24/94 8.3 param_file.pl LTX";
# -------------------------------------------------------------------------
# File name: param_file.pl
# Main program module: ev_bridge.pl
# Purpose: Process the device parameters from a .PARAM file
# History:
#   93/05/28  -WMK-  Original program.
#   94/02/24  -WMK-  Modified search of spec_name to allow spaces between
                     # and spec_name.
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
sub do_param_extraction {
local ($param_rec, $param_name, $min_value, $typ_value, $max_value, $meas_mode, $comment_string,
       $param_unit, $param_num, $spec_name, $cat_name, $cat_num,
       $param_count, $rsrv_wrd_file, $reserved_word, $remainder);

    &read_reserved_words;                                   # Open and read into $reserved_word_table

    foreach $param_file (@param_files) {            # Although there will be only 1 .param file for each test program.
        print "\nProcessing the Param File: $param_file\n";
        open (PARAM_FILE, $param_file) || die "Couldn't open source file: $param_file \n";
        while (!eof(PARAM_FILE)) {
            $/ = "\n";
            $line_buf = <PARAM_FILE>;                       # Read line from .param file
            if (($line_buf =~ /^\n/) ||                     # Gobble up blank lines amd remarks (#)
               (($line_buf =~ /^#/) && ($line_buf !~ /^#\s*spec_name/))) { next; }               

            &process_parameters;
        }
        close (PARAM_FILE);
    }
    &write_Param_objects;                                   # Write Param objects to .eva
    &write_Spec_objects;                                    # Write Spec objects to .eva
}   # end of sub do_param_extraction
# -------------------------------------------------------------------------
# -------------------------------------------------------------------------
sub read_reserved_words {
    $path = $0;
    $path =~ s,(/)?[^/]*$,$1,;                              # Find the path where ev_bridge.pl was executed
#   $rsrv_wrd_file = (($ENV{'dt'}) . "/customer/data/ReservedWords");
#   $rsrv_wrd_file = (($ENV{'dt'}) . "/customer/bin/ReservedWords");
#   $rsrv_wrd_file = (($ENV{'RWList'}) . "/ReservedWords");
#   open (RSRV_WD, $rsrv_wrd_file) || die "ERROR: Couldn't open file 'ReservedWords'.\n";
    open (RSRV_WD, join ('', $path, 'ReservedWords')) || die "ERROR: Couldn't open file 'ReservedWords'.\n";
    while (!eof(RSRV_WD)) {
        $/ = "\n";
        $line_buf = <RSRV_WD>;
        if (($line_buf =~ /^\n/) || ($line_buf =~ /^#/)) { next; }  # Gobble up blank lines amd remarks (#)
        $line_buf =~ s/\s+//g;                                      # Delete all spaces
        ($reserved_word, $remainder) = split (/=/, $line_buf, 2);
        $reserved_word_table{$reserved_word} = $reserved_word;
    }
    close (RSRV_WD);
}
# -------------------------------------------------------------------------
# -------------------------------------------------------------------------
sub process_parameters {
    if (($line_buf =~ /^#\s*spec_name/) && ($line_buf =~ /([^=]+)$/) && ($cat_name = $1)) {
#        print "param_count:$param_count\n";
        $cat_name =~ s/\s*//g;
        print "spec_name (.param) -> Category (.eva) = $cat_name\n";

        if ($cat_name =~ /^\d/) {
            $cat_name = ("C" . $cat_name);                  # If category name begins with numeric, prepend with 'C'
        }

        push (@cat_name, "$cat_name");
        $param_count = 0;
    } else {
#       $line_buf =~ s/,\s*,/,__,/g;                        # Substitute key word '__' for any blank columns (should work, but doesn't)
        while ($line_buf =~ s/,\s*,/,__,/g) {};             # Substitute key word '__' for any blank columns

        $line_buf =~ s/{(.*)}//;                            # Remove comment field from line_buf
        $comment_string = $1;                               # and store in comment_string
        $comment_string =~ s/^\s+//;                        # Delete leading and trailing spaces of comments
        $comment_string =~ s/\s+$//;

        $line_buf =~ s/\s//g;                               # Delete all spaces in remaining line_buf
#        print "line_buf:$line_buf\n";

    	($param_name, $min_value, $typ_value, $max_value, $meas_mode) = split (/,/, $line_buf, 6);
#        print "param line:$param_name:$min_value:$typ_value:$max_value:$meas_mode:$comment_string\n";


        # Rename param_name if it matches a reserved word
        if ($reserved_word_table{$param_name}) {
#            print "*** $param_name is a ReservedWord, changing name to $param_name", "_\n";
            print "WARNING: $param_name is a ReservedWord, changing name to $param_name", "_\n";
            $param_name = ($param_name . "_");
        }

        # Find units (V|A|S|z) and force to uppercase, except z (Hz)
        $min_value =~ s/(.)$/\U$1/ && ($min_value =~ s/Z$/z/); 
        $typ_value =~ s/(.)$/\U$1/ && ($typ_value =~ s/Z$/z/);
        $max_value =~ s/(.)$/\U$1/ && ($max_value =~ s/Z$/z/);
        ((! ($min_value =~ /__/)) && ($min_value =~ /(.)$/) && ($param_unit = $1)) ||
        ((! ($typ_value =~ /__/)) && ($typ_value =~ /(.)$/) && ($param_unit = $1)) ||
        ((! ($max_value =~ /__/)) && ($max_value =~ /(.)$/) && ($param_unit = $1));
        # If no units, set to SCALAR
        if ($param_unit =~ /z/) { $param_unit = Hz; }
        if (! (($param_unit =~ /V/) || ($param_unit =~ /A/) || ($param_unit =~ /S/) || ($param_unit =~ /Hz/))) {
            $param_unit = SCALAR;
        }

        $specs_table{$param_name, $cat_name, 'Min'} = $min_value;
        $specs_table{$param_name, $cat_name, 'Typ'} = $typ_value;
        $specs_table{$param_name, $cat_name, 'Max'} = $max_value;

        # Add parameter name, parameter unit and comment to param_rec; increment parameter count
        if (! $param_name_exists{$param_name}) {
            push (@param_rec, "$param_name:$param_unit:$meas_mode:$comment_string");
            ($param_name_exists{$param_name})++;
            $param_count++;
        }
    }
}
# -------------------------------------------------------------------------
# -------------------------------------------------------------------------
sub write_Param_objects {
    foreach $param_rec (@param_rec) {
        ($param_name, $param_unit, $meas_mode, $comment_string) = split (/:/, $param_rec);
        print EVA "Param ", $param_name, " {\n";
        print EVA "\tComment = \"", $comment_string, "\";\n";
        print EVA "\tType = ", $param_unit, ";\n";

        # Create only 2 SpecTables - AC_SpecTable for 'S' and 'Hz'
        #                            DC_SpecTable for 'V', 'A' and non-unit parameters (SCALAR)
        if (($param_unit =~ /S$/) || ($param_unit =~ /Hz/)) { 
            print EVA "\tSpec = AC_SpecTable", ";\n";
        } else {
            print EVA "\tSpec = DC_SpecTable", ";\n";
        }

#        print EVA "\tMeas = Expr { String = "#"; Value = 20nS; Mode = Output; }\n";

        foreach $cat_name (@cat_name) {
            print EVA "\t", $cat_name, " {\n";
            if (! (($specs_table{$param_name, $cat_name, 'Min'}) =~ /__/)) { 
                print EVA "\t\tMin = Expr { String = \"", $specs_table{$param_name, $cat_name, 'Min'}, "\"; }\n";
            }
            if (! (($specs_table{$param_name, $cat_name, 'Typ'}) =~ /__/)) {
                print EVA "\t\tTyp = Expr { String = \"", $specs_table{$param_name, $cat_name, 'Typ'}, "\"; }\n";
            }
            if (! (($specs_table{$param_name, $cat_name, 'Max'}) =~ /__/)) {
                print EVA "\t\tMax = Expr { String = \"", $specs_table{$param_name, $cat_name, 'Max'}, "\"; }\n";
            }
            print EVA "\t}\n";
        }
        print EVA "}\n";
    }
}
# -------------------------------------------------------------------------
# -------------------------------------------------------------------------
sub write_Spec_objects {
    $cat_num   = 0;
    $param_num = 0;
    print EVA "Spec DC_SpecTable {\n";
    foreach $cat_name (@cat_name) { print EVA "\tCategory[", $cat_num++, "] = ", $cat_name, ";\n"; }
    foreach $param_rec (@param_rec) {
        ($param_name, $param_unit) = split (/:/, $param_rec);
        if ((! ($param_unit =~ /S$/)) && (! ($param_unit =~ /Hz/))) {
            print EVA "\tParam[", $param_num++, "] = ", $param_name, ";\n";
        }
    }
    print EVA "}\n";
    $cat_num   = 0;
    $param_num = 0;
    print EVA "Spec AC_SpecTable {\n";
    foreach $cat_name (@cat_name) { print EVA "\tCategory[", $cat_num++, "] = ", $cat_name, ";\n"; }
    foreach $param_rec (@param_rec) {
        ($param_name, $param_unit) = split (/:/, $param_rec);
        if (($param_unit =~ /S$/) || ($param_unit =~ /Hz/)) {
            print EVA "\tParam[", $param_num++, "] = ", $param_name, ";\n";
        }
    }
    print EVA "}\n";
}
# -------------------------------------------------------------------------
$result = 1;            # Return flag for require()
