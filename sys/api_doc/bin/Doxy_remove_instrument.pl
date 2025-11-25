#!/usr/bin/perl

#########################################################
# Copyright (C) LTX-Credence Corporation 2009           #
#               ALL RIGHTS RESERVED                     #
#########################################################
# Doxy_extract_examples.pl - extracts examples from code#
#                           sections in Doxygen mark-up #
#                                                       #
#########################################################

######################################
##   External Module Declarations   ##
######################################
use File::Find;
use Getopt::Std;

######################################
##  Process Command Line Arguments  ##
######################################
$argc = $#ARGV;
getopts('vhf:o:i:');
 
$FileName        = $opt_f;
$ex_instrument   = $opt_i;
$Help            = $opt_h;
$OutFileName     = $opt_o;
$verbose         = $opt_v;

if ($argc < 0 || $Help || !$FileName) {
   &usage;
   exit;
}

my $ok_to_print = 0;
my $in_block = 0;
my $in_synopsis_block = 0;
my $got_synopsis_block = 0;
my $in_table = 0;
my $in_row = 0;
my $in_header = 0;
my $col_count = 0;
my @words;
my $indent = "";
my $entry = "";
my $prior_line = "";
my $API_name = "";
my @instruments = "";
my $instrument = "";
my %supported;
my @skip = 0;
my $error_count = 0;
my $pin_row = 0;
my $in_startcell= 0;
my $name_match = 0;

my $FILEIN;
my $FILEOUT;
my $prefix = "\nFile $in_filename :";

######################################
##             Main Body            ##
######################################
my @tableCheck = ("/vobs/sys/api_doc/bin/Doxy_tableCheck.pl", "-f", $FileName);
$error_count = system(@tableCheck);
if ( $error_count) {
	&Bailout("Input file $FileName has table mismatches which must be fixed first, quitting!");
}

&open_input_file;
&open_output_file;
while ( $entry = <INFILE> ) {
    # Parse synopsis for API, parse tables for
    # supported instruments.
    $ok_to_print = 1;
    if ( $entry !~ /^\s*$/ ) {
        &Synopsis;
        &Table;
    }
    if ($ok_to_print) {
    	print OUTFILE $entry; }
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
    print STDOUT "Instrument $ex_instrument successfully removed from $name_match tables.\n";
	exit 0;}
else {
	print STDERR "Error: No match found for instrument name $ex_instrument\n\n";
    exit 1;
    }

######################################
##           Subroutines            ##
######################################
sub usage {
   print STDOUT "Usage: $0 -f infile -i instrument [-o outfile] [-v (verbose)]\n";
   print STDOUT "\n Removes the selected instrument from Synopsis tables of the input file.\n";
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
        ($verbose) && print STDOUT "Found a Synopsis section in $entry";
        }
    }

sub Table {

    if (($entry) && ( $in_table ) && ( $got_synopsis_block )){
        if (( $entry =~ /^\s*\@endtable\s*/ )) {
            ($verbose) && print STDOUT "$pin_row Found an EndTable section in $entry";
            $in_table = 0;
            ($verbose) && print STDOUT "Found instruments @instruments support API $routine_name\n";
            ($verbose) && print STDOUT "-----------------------\n";
            @instruments = "";
            }
        elsif ( $entry =~ /^\s*\@startrow\s*$/ ) {
            $in_row++;
            $pin_row = 0;
            $col_count = 0;
            ($verbose) && print STDOUT "$pin_row Found startrow\n";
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
                ($verbose) && print STDOUT "Found likely instrument name, at column $col_count,$entry\n";
                $instrument = &GetInstrumentName($entry);
                ($verbose) && print STDOUT "Got instrument name, at column $col_count,$instrument\n";
                $instruments[$col_count] = $instrument;
                if ( $instrument eq $ex_instrument ) {
                  	($verbose) && print STDOUT "Got instrument name match, at column $col_count, $instrument and $ex_instrument\n";                
                	$skip[$col_count] = 1;
                	$ok_to_print = 0;
                    $name_match++;
                }
                else {
                  	($verbose) && print STDOUT "Got no instrument name match, at column $col_count, $instrument $ex_instrument\n";                
                	$skip[$col_count] = 0;
                }
            }
            else {
                $instruments[$col_count] = "";
                $skip[$col_count] = 0;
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
			    }
       		elsif (( $in_cell ) && ($entry =~ /\}/)) {
                # closing brace ends multi-line cell
            	$in_cell = 0;
            	}
            if ( $skip[$col_count] ) {
                ($verbose) && print STDOUT "Skipping print of column entry, at column $col_count\n";                
                $ok_to_print = 0;
                }
            if ((! $in_startcell ) && (! $in_cell )) {
                $col_count++;}
            }
        }
    elsif (( $entry =~ /^\s*\@starttable\s*$/ ) 
            && ( $got_synopsis_block )) {
        ($verbose) && print STDOUT "Found a Table section in $entry";
        if ($in_table) {
        	print STDERR "Reached starttable without endtable, after $routine_name\n"
            }
        $in_table = 1;
        $in_row = 0;
        $col_count = 0;
        @skip = 0;
        }
    elsif (( $entry =~ /^\s*\@par Description\s*$/ ) 
            && ( $got_synopsis_block )) {
        $got_synopsis_block = 0;
        }
    }
}

sub GetInstrumentName {
# extract the instrument name from the Doxygen
    $local_entry = $_[0];
    $local_instrument = "";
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
