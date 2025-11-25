#!/usr/bin/perl

#########################################################
# Copyright (C) LTX-Credence Corporation 2014           #
#               ALL RIGHTS RESERVED                     #
#########################################################
# Doxy_add_instrument.pl - add an instrument to the     #
#                          .h file synopsis tables.     #
#                                                       #
#########################################################

######################################
##   External Module Declarations   ##
######################################
use strict;
use vars qw($opt_f $opt_i $opt_c $opt_a $opt_h $opt_o $opt_v);
use Getopt::Std;

######################################
##  Process Command Line Arguments  ##
######################################
my $argc = $#ARGV;
getopts('vhf:o:i:c:a:');
 
my $FileName        = $opt_f;
my $add_instrument  = $opt_i;
my $copy_instrument = $opt_c;
my $after_instrument= $opt_a;
my $Help            = $opt_h;
my $OutFileName     = $opt_o;
my $verbose         = $opt_v;

if ($argc < 0 || $Help ) {
   &usage;
   exit;
}

if (!$add_instrument || !$copy_instrument || !$after_instrument || !$FileName) {
   &Bailout("Required arguments are missing.");
   exit;
}

my $ok_to_print = 0;
my $in_synopsis_block = 0;
my $got_synopsis_block = 0;
my $in_table = 0;
my $in_row = 0;
my $col_count = 0;
my $entry = "";
my $copy_entry = "";
my $API_name = "";
my @instruments = "";
my $instrument = "";
my $copy_column = 0;
my $after_column = 0;
my $in_startcell = 0;
my $in_cell = 0;
my $name_match = 0;
my $add_header = "";
my $in_line_no = 0;
my $out_line_no = 0;
my $FILEIN;
my $FILEOUT;

######################################
##             Main Body            ##
######################################
my @tableCheck = ("/vobs/sys/api_doc/bin/Doxy_tableCheck.pl", "-f", $FileName);
my $error_count = system(@tableCheck);
if ( $error_count) {
	&Bailout("Input file $FileName has table mismatches which must be fixed first, quitting!");
}

&open_input_file;
&open_output_file;
while ( $entry = <INFILE> ) {
    # Parse synopsis for API, parse tables for
    # supported instruments.
    $in_line_no++;
    $ok_to_print = 0;
    if ( $entry !~ /^\s*$/ ) {
        &Synopsis;
        &Table;
    }
    print OUTFILE $entry;
    $out_line_no++;
    if ($ok_to_print) {
    	print OUTFILE $copy_entry; 
        $out_line_no++;
        $ok_to_print = 0;
        }
    }
close(FILEIN);
close(FILEOUT);

if ( $OutFileName) {
    @tableCheck = ("/vobs/sys/api_doc/bin/Doxy_tableCheck.pl", "-f", $OutFileName);
    $error_count = system(@tableCheck);
    if ( $error_count) {
	    &Bailout("Output file $OutFileName has table mismatches which must be fixed");
    }
}

if ( $name_match ) {
    print STDOUT "Instrument $add_instrument successfully added to $name_match tables.\n";
	exit 0;}
else {
	print STDERR "Error: Could be no match found for instrument name $copy_instrument or $after_instrument\n\n";
    exit 1;
    }

######################################
##           Subroutines            ##
######################################
sub usage {
   print STDOUT "Usage: $0 -f infile -i instrument \n";
   print STDOUT "        -c copy_instrument -a after_instrument\n";
   print STDOUT "        [-o outfile] [-v (verbose)]\n";
   print STDOUT "\n Adds the named instrument to Synopsis tables of the input file.\n";
   print STDOUT " The named instrument is added to Synopsis tables of the input file,\n";
   print STDOUT " by copying the copy_instrument info to the table after the\n";
   print STDOUT " after_instrument column.\n";
}

sub Bailout {
    &usage;
    print STDERR "\n$0: $_[0]\n";
    exit 1;
    }

sub open_input_file {
   if ($FileName) {
      open(INFILE,"$FileName") 
         or die "Unable to open input file '$FileName'\n";
      select INFILE;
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

sub Synopsis {
    # Synopsis should be the first block after the leading /**
    if ( $in_synopsis_block ) {
        
        if (($entry) && ($entry =~ /^\s*\@/ )) {
            # in Synopsis until we reach @something
            $in_synopsis_block = 0;
            $got_synopsis_block = 1;
            }
        }
        else {
            # in Synopsis
            if ($entry =~ /[A-Z][A-Z]+\.[A-Z][a-zA-Z0-9]*/ ) {
                $API_name =~ s|^\s*||;
            }
    elsif (($entry) && ( $entry =~ /^\s*\@par\s+Synopsis\s*$/ )) {
        $in_synopsis_block = 1;
        ($verbose) && print STDOUT "$in_line_no $out_line_no Found a Synopsis section in $entry";
        }
    }

sub Table {

    if (($entry) && ( $in_table ) && ( $got_synopsis_block )){
        if (( $entry =~ /^\s*\@endtable\s*/ )) {
            ($verbose) && print STDOUT "$in_line_no $out_line_no Found an EndTable section in $entry";
            $in_table = 0;
            ($verbose) && print STDOUT "Found instruments @instruments support API $API_name\n";
            ($verbose) && print STDOUT "-----------------------\n";
            @instruments = "";
            }
        elsif ( $entry =~ /^\s*\@startrow\s*$/ ) {
            $in_row++;
            $col_count = 0;
            ($verbose) && print STDOUT "$in_line_no $out_line_no Found startrow\n";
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
                ($verbose) && print STDOUT "$in_line_no $out_line_no Found likely instrument name, at column $col_count,$entry\n";
                $instrument = &GetInstrumentName($entry);
                ($verbose) && print STDOUT "Got instrument name, at column $col_count,$instrument\n";
                $instruments[$col_count] = $instrument;
                if ( $instrument eq $copy_instrument ) {
                  	($verbose) && print STDOUT "Got copy instrument name match, at column $col_count, $instrument and $copy_instrument\n";                
                	$copy_column = $col_count;
                }
                if ( $instrument eq $after_instrument ) {
                  	($verbose) && print STDOUT "Got after_instrument name match, at column $col_count, $instrument and $after_instrument\n";                
                	$after_column = $col_count;
                	$ok_to_print = 1;
                    $add_header = $entry;
                    $add_header =~ s/$after_instrument/$add_instrument/;
                    if ( $add_header == $entry ) {
                    	$add_header =~ s/\{.*\}/\{ $add_instrument \}/;
                    }
                    $copy_entry = $add_header;
                    $name_match++;
                }
                if (( $instrument ne $after_instrument ) && ( $instrument ne $copy_instrument )){
                  	($verbose) && print STDOUT "Got no instrument name match, at column $col_count, $instrument $add_instrument\n";                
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
                ($verbose) && print STDOUT "$in_line_no $out_line_no Found multi-row cell, at column $col_count,$entry\n";
			    }
       		elsif (( $in_cell ) && ($entry =~ /\}/)) {
                # closing brace ends multi-line cell
            	$in_cell = 0;
                ($verbose) && print STDOUT "$in_line_no $out_line_no Found closing brace for multi-row cell, at column $col_count,$entry\n";
            	}
            if ( $copy_column == $col_count ) {
                ($verbose) && print STDOUT "$in_line_no $out_line_no Copying column entry, at column $col_count\n";                
                $copy_entry = $entry;
                $ok_to_print = 0;
                if ( $copy_column > $after_column) {
                    &Bailout("Cannot copy an instrument that is listed after the 'after' instrument");
                    }
                }
            if ( $after_column == $col_count ) {
                ($verbose) && print STDOUT "$in_line_no $out_line_no After column entry, at column $col_count\n";
                if ( $copy_column > 0 ) {
                	$ok_to_print = 1;
                }
                else {
                	&Bailout("Copy instrument $copy_instrument not found in table");
                }
                }
            if ((! $in_startcell ) && (! $in_cell )) {
                $col_count++;}
            }
        }
    elsif (( $entry =~ /^\s*\@starttable\s*$/ ) 
            && ( $got_synopsis_block )) {
        ($verbose) && print STDOUT "$in_line_no $out_line_no Found a Table section in $entry";
        if ($in_table) {
        	print STDERR "Reached starttable without endtable, after $API_name\n"
            }
        $in_table = 1;
        $in_row = 0;
        $col_count = 0;
        $copy_entry = "";
        $copy_column = 0;
        $after_column = 0;
        }
    elsif (( $entry =~ /^\s*\@par Description\s*$/ ) 
            && ( $got_synopsis_block )) {
        $got_synopsis_block = 0;
        }
    }
}

sub GetInstrumentName {
# extract the instrument name from the Doxygen
my $local_entry = $_[0];
my $local_instrument = "";
    $_ = $local_entry;
    chomp;
    if ( $local_entry =~ /^\s*\@stackheader\d+\{/ ) {
        # for example, @stackheader9{ D,P,I,N,9,6,-,1,6 }
        s|^\s*\@stackheader\d+\{||;
        s|\s*||g;
        s|,,| |g;
        s|,||g;
        s|\}||;
        $local_instrument = $_;
        }
    elsif ( $local_entry =~ /^\s*\@stackheader[A-Z][a-zA-Z0-9_]*\s*$/ ) {
        # for example, @stackheaderDIBUCBIT
        s|^\s*\@stackheader||;
        s|\s*||g;
        $local_instrument = $_;
        }
    elsif ( $local_entry =~ /^\s*\@header\{/ ) {
        # formatted with HTML markup, or plain text
        s|^\s*\@header\{\s*||;
        s|\s*\}\s*||;
        s|</?center>||g;
        s|<br>||g;
        s|&amp;|&|g;
        $local_instrument = $_;
        }
    return $local_instrument;
}
