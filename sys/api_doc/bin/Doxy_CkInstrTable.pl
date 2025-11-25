#!/usr/bin/perl

#########################################################
# Copyright (C) LTX-Credence Corporation 2015           #
#               ALL RIGHTS RESERVED                     #
#########################################################
# Doxy_CkInstrTable.pl - compare the instrument         #
#                         synopsis tables of 2 .h files.#
#                                                       #
#########################################################

######################################
##   External Module Declarations   ##
######################################
use strict;
use vars qw($opt_f $opt_i $opt_h $opt_t $opt_o $opt_v);
use Getopt::Std;

######################################
##  Process Command Line Arguments  ##
######################################
my $argc = $#ARGV;
getopts('vhf:t:i:o:');
 
my $RefFileName     = $opt_f;
my $TestFileName    = $opt_t;
my $OutFileName     = $opt_o;
my $CkInstrument    = $opt_i;
my $Help            = $opt_h;
my $verbose         = $opt_v;

if ($argc < 0 || $Help ) {
   &usage;
   exit;
}

if (!$RefFileName || !$TestFileName ) {
   &Bailout("Required arguments are missing.");
   exit;
}

my $in_synopsis_block = 0;
my $got_synopsis_block = 0;
my $in_table = 0;
my $table_count = 0;
my $in_row = 0;
my $first_cell = 0;
my $col_count = 0;
my $col_count_prev = 0;
my $no_args = 0;
my $CkColumn = 0;
my $entry = "";
my $arg = "";
my $copy_entry = "";
my $API_name = "";
my $API_key = "";
my @instruments = "";
my $instrument = "";
my %instrumentList = "";
my $in_startcell = 0;
my $in_cell = 0;
my $name_match = 0;
my $add_header = "";
my $ref_line_no = 0;
my $test_line_no = 0;
my $REFFILE;
my $TESTFILE;
my %RefAPIs;
my %TestAPIs;
my $inTestFile = 0;
my $errorCount = 0;
my $mismatchCount = 0;
my $all_instr = 0;
if (! $CkInstrument ) { 
    $all_instr = 1;}
######################################
##             Main Body            ##
######################################

foreach my $file ($RefFileName, $TestFileName) {
    my @tableCheck = ("/vobs/sys/api_doc/bin/Doxy_tableCheck.pl", "-f", $file);
    my $error_count = system(@tableCheck);
    if ( $error_count) {
	    &Bailout("Input file $file has table mismatches which must be fixed first, quitting!");
    }
}

&open_ref_file;
&open_test_file;

while ( $entry = <REFFILE> ) {
    # Parse synopsis for API, parse tables for
    # supported instruments.
    $ref_line_no++;
    &Synopsis;
    &Table;
    }
close(REFFILE);
$inTestFile = 1;
$col_count_prev = 0;
&open_output_file;
while ( $entry = <TESTFILE> ) {
    # Parse synopsis for API, parse tables for
    # supported instruments.
    $test_line_no++;
    &Synopsis;
    &Table;
    if ($OutFileName) {
        print OUTFILE $entry;
        }
    }
close(TESTFILE);
if ($OutFileName) {
    close(OUTFILE);
    }

&CompareResults;
    
if ($errorCount) {
	print STDOUT "$errorCount Errors found!\n"; }
elsif ($mismatchCount) {
	print STDOUT "$mismatchCount column mismatches found.\n"; }
else {
	print STDOUT "No problems found.\n";}
    
exit $errorCount+$mismatchCount;

######################################
##           Subroutines            ##
######################################
sub usage {
   print STDOUT "Usage: $0 -f RefFile -t TestFile [ -i instrument ] \n";
   print STDOUT "        [ -o RepairFile ] [-v (verbose)]\n";
   print STDOUT "\n Checks the instrument synopsis tables in TestFile\n";
   print STDOUT "against the tables for the same API in RefFile\n";
   print STDOUT "and prints differences. If an individual instrument\n";
   print STDOUT "is specified with -i, only that instrument is checked.\n";
   print STDOUT "Otherwise, all instruments in the RefFile are checked in the TestFile.\n";
   print STDOUT "By default, errors are printed to the screen. If a -o RepairFile is given,\n";
   print STDOUT "an attempt is made to correct errors into the output file.\n";
}

sub Bailout {
    &usage;
    print STDERR "\n$0: $_[0]\n";
    exit 1;
    }

sub open_ref_file {
   if ($RefFileName) {
      open(REFFILE,"< $RefFileName") 
         or die "Unable to open input file '$RefFileName'\n";
      select REFFILE;
   }
}

sub open_test_file {
   if ($TestFileName) {
      open(TESTFILE,"< $TestFileName") 
         or die "Unable to open input file '$TestFileName'\n";
      select TESTFILE;
   }
}

sub open_output_file { 
   if ($OutFileName) {
      open(OUTFILE,">$OutFileName") 
         or die "Unable to open output file '$OutFileName'\n";
      system "chmod 777 $OutFileName";
      select OUTFILE;
   }
   else {
      select STDOUT;
   }
}

sub CompareResults {
my $API = "";
my $instr = "";
my $ref = "";
my $test = "";
foreach $API (keys(%RefAPIs)) {
    foreach $instr (keys %{ $RefAPIs{$API} } ) {
        foreach $arg (keys %{ $RefAPIs{$API}{$instr} }) {
        	($verbose) && print STDOUT "API $API instrument $instr argument $arg\n";
        	($verbose) && print STDOUT " Ref: $RefAPIs{$API}{$instr}{$arg} Test:$TestAPIs{$API}{$instr}{$arg}\n";
            if (! exists($TestAPIs{$API}{$instr}{$arg})) {
                print STDOUT "API $API instrument $instr argument $arg not found in test file\n";
                $errorCount++;
                }            
            else {
                $_ = $RefAPIs{$API}{$instr}{$arg};
                s|^\s*||;
                s|\s*$||;
                $ref = $_;
                $_ = $TestAPIs{$API}{$instr}{$arg};
                s|^\s*||;
                s|\s*$||;
                $test = $_;
            
                if ( $ref ne $test) {
                    print STDOUT "Mismatch found in API $API instrument $instr argument $arg\n";
                    print STDOUT " Ref: $ref\n Test:$test\n";
                    $errorCount++;
                    }
                }
            }
        }
    }
}

sub Synopsis {
    # Synopsis should be the first block after the leading /**
    if ( $in_synopsis_block ) {
        
        if (($entry) && ($entry =~ /^\s*\@/ )) {
            # in Synopsis until we reach @something
        	($verbose) && print STDOUT "$ref_line_no $test_line_no Found end of Synopsis section in $entry";
            $in_synopsis_block = 0;
            $got_synopsis_block = 1;
            if (! $API_name ) {
            	print STDOUT "$ref_line_no $test_line_no API name not found, setting to unknown.\n";
            	$API_name = "unknown";
                $errorCount++;
                }
            }
        elsif ($entry =~ /[A-Z][A-Z]+\.[A-Z][a-zA-Z0-9]*/ ) {            
            $API_name = &GetAPIName($entry);
            if ((! $inTestFile) && (exists($RefAPIs{$API_name}))) {
            	($verbose) && print STDOUT "$ref_line_no $test_line_no Found duplicate API name $API_name\n";
            	my $doc_count = 2;
                while ((exists($RefAPIs{$API_name."_sig_".$doc_count})) && ($doc_count < 10)) {
                	$doc_count++;
                    }
                $API_name = $API_name."_sig_".$doc_count;
            	}
            elsif (($inTestFile) && (exists($TestAPIs{$API_name}))) {
            	($verbose) && print STDOUT "$ref_line_no $test_line_no Found duplicate API name $API_name\n";
            	my $doc_count = 2;
                while ((exists($TestAPIs{$API_name."_sig_".$doc_count})) && ($doc_count < 10)) {
                	$doc_count++;
                    }
                $API_name = $API_name."_sig_".$doc_count;
            	}
        	($verbose) && print STDOUT "$ref_line_no $test_line_no Found API name $API_name\n";
            if ($entry =~ /^\s*-?\s*[A-Z][A-Z]+\.[A-Z][a-zA-Z0-9]*\s*\(\s*\)/ ) {
            	$no_args = 2; # add two columns to account for not having argument and I/O columns
        		($verbose) && print STDOUT "$ref_line_no $test_line_no Found API entry with no args\n";
                }
            }
        }
    elsif (($entry) && ( $entry =~ /^\s*\@par\s+Synopsis\s*$/ )) {
        $in_synopsis_block = 1;
        ($verbose) && print STDOUT "$ref_line_no $test_line_no Found a Synopsis section in $entry";
        }
}

sub Table {

    if (($entry) && ( $in_table ) && ( $got_synopsis_block )){
        if (( $entry =~ /^\s*\@endtable\s*/ )) {
            ($verbose) && print STDOUT "$ref_line_no $test_line_no Found an EndTable section in $entry";
            $in_table = 0;
            ($verbose) && print STDOUT "Found instruments @instruments support API $API_key\n";
            ($verbose) && print STDOUT "-----------------------\n";
            @instruments = "";
            
            if ((! $all_instr) && (! $name_match )) {
            	print STDOUT "Found no match for instrument $CkInstrument at API $API_key\n";
                $errorCount++;
                }
            $name_match = 0;
            if (($col_count_prev) && ($col_count_prev != $col_count)) {
            	if ($col_count_prev == $col_count + $no_args) {
                	$col_count += $no_args;
            	    ($verbose) && print STDOUT "$ref_line_no $test_line_no Found mismatched column fixed by \$no_args $no_args count $col_count vs. $col_count_prev at API $API_key\n";
                    }
                else {
            	    print STDOUT "$ref_line_no $test_line_no Found mismatched column count $col_count vs. $col_count_prev at API $API_key\n";
                    $mismatchCount++;
                    }
                }
            $col_count_prev = $col_count;
            $no_args = 0;
            
            }
        elsif ( $entry =~ /^\s*\@startrow\s*$/ ) {
            $in_row++;
            $col_count = 0;
            $first_cell = 1;
            ($verbose) && print STDOUT "$ref_line_no $test_line_no Found startrow\n";
            }
        elsif ( $entry =~ /^\s*\@startcell\s*$/ ) {
            $in_startcell= 1;
			}
        elsif ( $entry =~ /^\s*\@endcell\s*$/ ) {
            $in_startcell= 0;
            $col_count++;
			}
        elsif (( $in_row == 1 ) && ( $entry !~ /^\s*\@endrow\s*$/ )) {
            # in the table header, get the instrument names
            if ( ($col_count >= 3) || ( &GetInstrumentName($entry) )) {
                # found likely instrument name
                ($verbose) && print STDOUT "$ref_line_no $test_line_no Found likely instrument name, at column $col_count,$entry\n";
                $instrument = &GetInstrumentName($entry);
                ($verbose) && print STDOUT "Got instrument name, at column $col_count,$instrument\n";
                $instruments[$col_count] = $instrument;
                if (( $all_instr ) && (! $inTestFile )){
                	$instrumentList{$instrument} = 1; 
                    $name_match = 1;
                    }               
                elsif ( $instrument eq $CkInstrument ) {
                  	($verbose) && print STDOUT "Got instrument name match, at column $col_count, $instrument\n";                
                	$CkColumn = $col_count;
                    $name_match = 1;
                	}
            	}
            else {
                $instruments[$col_count] = "";
                }
            if (! $in_startcell ) {
                $col_count++;
                }
            }
        elsif (( $in_row > 1 ) && ( $entry !~ /^\s*\@endrow\s*$/ )) {
            # later in the table, look for instrument support
            if (( $entry =~ /^\s*\@.*(cell|header).*\{.*\s*$/ ) && ($entry !~ /\}/)) {
                # multi-line cell
                $in_cell = 1;
                ($verbose) && print STDOUT "$ref_line_no $test_line_no Found multi-row cell, at column $col_count,$entry\n";
			    }
       		elsif (( $in_cell ) && ($entry =~ /\}/)) {
                # closing brace ends multi-line cell
            	$in_cell = 0;
                ($verbose) && print STDOUT "$ref_line_no $test_line_no Found closing brace for multi-row cell, at column $col_count,$entry\n";
            	}
                
            if (( ! $in_cell ) && ( $first_cell == 1 )) {
                $arg = &GetArgName($entry);
                $first_cell = 0;
                ($verbose) && print STDOUT "$ref_line_no $test_line_no Found likely argument name $arg, at column $col_count,$entry\n";
                }
            if ((! $inTestFile) && (( $CkColumn == $col_count ) ||
                 ($all_instr && ($col_count >= 3)))) {
                ($verbose) && print STDOUT "$ref_line_no $test_line_no Copying ref column entry, at column $col_count $API_key $instruments[$col_count] $arg $entry\n";                
                $RefAPIs{$API_key}{$instruments[$col_count]}{$arg} = $entry;
                }
            elsif (($inTestFile) && (( $CkColumn == $col_count ) ||
            	($all_instr && ($col_count >= 3) && 
                (exists($instrumentList{$instrument}))))) {
                	($verbose) && print STDOUT "$ref_line_no $test_line_no Copying test column entry, at column $col_count $API_key $instruments[$col_count] $arg $entry\n";                
                	$TestAPIs{$API_key}{$instruments[$col_count]}{$arg} = $entry;
					if ($OutFileName) {
                        if ((exists($RefAPIs{$API_key}{$instruments[$col_count]}{$arg})) &&
                            ($RefAPIs{$API_key}{$instruments[$col_count]}{$arg} ne $TestAPIs{$API_key}{$instruments[$col_count]}{$arg})) {
                             $entry = $RefAPIs{$API_key}{$instruments[$col_count]}{$arg};
                			 ($verbose) && print STDOUT "$ref_line_no $test_line_no Repairing test column entry, at column $col_count $API_key $instruments[$col_count] $arg $entry\n";                
                             }
                        }
                }
                
            if ((! $in_startcell ) && (! $in_cell )) {
                $col_count++;
                }
            else {
            	($verbose) && print STDOUT "$ref_line_no $test_line_no column $col_count increment skipped.\n";
                }
            }
        }
    elsif (( $entry =~ /^\s*\@starttable\s*$/ ) 
            && ( $got_synopsis_block )) {
        ($verbose) && print STDOUT "$ref_line_no $test_line_no Found a Table section in $entry";
        if ($in_table) {
        	print STDERR "Reached starttable without endtable, after $API_key\n"
            }
        $in_table = 1;
        $table_count++;
        if (! $API_name) {
        	$API_name = "Unknown";
            }
        if ( $table_count > 1 ) {
        	$API_key = $API_name."_proto".$table_count
        	}
        else {
        	$API_key = $API_name;
            }
        $in_row = 0;
        $col_count = 0;
        $copy_entry = "";
        }
    elsif (( $entry =~ /^\s*\@par Description\s*$/ ) 
            && ( $got_synopsis_block )) {
        $got_synopsis_block = 0;
        $API_name = "";
        $table_count = 0;
        $no_args = 0;
        }
}

sub GetInstrumentName {
# extract the instrument name from the Doxygen
my $local_entry = $_[0];
my $local_instrument = "";
    if ( $local_entry =~ /^\s*\@stackheader\d+\{/ ) {
        # for example, @stackheader9{ D,P,I,N,9,6,-,1,6 }
        $_ = $local_entry;
        chomp;
        s|^\s*\@stackheader\d+\{||;
        s|\s*||g;
        s|,,| |g;
        s|,||g;
        s|\}||;
        $local_instrument = $_;
        }
    elsif ( $local_entry =~ /^\s*\@stackheader[A-Z][a-zA-Z0-9_]*\s*$/ ) {
        # for example, @stackheaderDIBUCBIT
        $_ = $local_entry;
        chomp;
        s|^\s*\@stackheader||;
        s|\s*||g;
        $local_instrument = $_;
        }
    elsif ( $local_entry =~ /^\s*\@header\{/ ) {
        # formatted with HTML markup, or plain text
        $_ = $local_entry;
        chomp;
        s|^\s*\@header\{\s*||;
        s|\s*\}\s*||;
        s|</?center>||g;
        s|<br>||g;
        s|&amp;|&|g;
        $local_instrument = $_;
        }
    return $local_instrument;
}

sub GetArgName {
# extract the argument name from the Doxygen
 my $local_entry = $_[0];
	$_ = $local_entry;
    s|^\s*\@cell\{||;
    s|\}||;
    my @arg_list = split(' ', $_);
    my $local_arg = @arg_list[-1];
    return $local_arg;
}


sub GetAPIName {
# This routine finds the name of an API routine by working backwards
# from the open parenthesis.
my $local_entry = $_[0];
my $routine_name;
my @words;
my $word;
    $_ = $local_entry;
    s|&amp;|&|g;      # fix HTML ampersands
    s|&lt;|>|g;       # fix HTML less-than
    s|&gt;|<|g;       # fix HTML greater-than
    s|</?t(r\|d)>||g; # remove table row tags
    s|//*$||g;        # strip off comment text
    s|/\**$||g;
    s|^\s*-\s*||;     # strip off Doxygen bullet
    
    if ( $_ =~ /\(/ ) {
        #( $verbose ) && print STDOUT "Found open paren in $_\n";
        @words = split(' ', $_);

        my $index = 0;
        foreach $word (@words) {
            # look for open paren
            if ( $word =~ /^\(/ ) {
                # word starts with paren, routine name was prior word
                $routine_name = $words[--$index];
                last;
                }
            elsif ( $word =~ /\(/ ) {
                # word contains an open paren
                $routine_name = substr($word, 0, index($word, '('));
                last;
                }
            $index++;
            }
    } 
    else {
        # no open parenthesis, presume it is on next line
        #( $verbose ) && print STDOUT "Found no open paren in $_\n";
        @words = split(' ', $_);
        $routine_name = $words[@words - 1];
    }
    ( $verbose ) && print STDOUT "Found routine_name $routine_name\n";
    return $routine_name;
}
