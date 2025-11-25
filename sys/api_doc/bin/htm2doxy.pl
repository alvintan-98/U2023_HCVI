#!/usr/bin/perl

#########################################################
# Copyright (C) LTX-Credence Corporation 2009           #
#               ALL RIGHTS RESERVED                     #
#########################################################
# Doxy_clean - Removes doxygen documentation from files #
#                                                       #
# Rev  Date    Who  Description                         #
# ---  ------  ---  ----------------------------------  #
# 1.0  071709  GLM  Initial release                     #
#########################################################

######################################
##   External Module Declarations   ##
######################################
use File::Find;
use Getopt::Std;

######################################
##  Process Command Line Arguments  ##
######################################
my $prog = $0;
my $path = "";
my $verbose_sw = "";
my $doc_file_root="";

$argc = $#ARGV;
getopts('hvf:d:');

$hFileName       = $opt_f;
$DocFileName     = $opt_d;
$verbose         = $opt_v;
$Help            = $opt_h;

if ($argc < 0 || $Help || !$hFileName || !$DocFileName) {
   &usage;
   exit;
}
else {
    if (index($DocFileName, ".", -1) > 0) {
        $doc_file_root=substr($DocFileName, 0, index($DocFileName, ".", -1));
        }
    else {
        $doc_file_root = $DocFileName;
        }
    ($verbose) && print STDOUT "Found doc_file_root $doc_file_root\n";
    }

if ($verbose) {
    $verbose_sw = " -v";
    }
    
&Get_prog_and_path;

######################################
##             Main Body            ##
######################################
my $cmd;
my $sts = 0;


$cmd = "perl " . $path . "Doxy_parse -f $DocFileName -o $doc_file_root" . ".dox $verbose_sw";
    ($verbose) && print STDOUT "Cmd is $cmd\n";
$sts = system ($cmd);

if ( $sts == 0 ) {
    $cmd = "perl " . $path . "Doxy_parse_pass2.pl -f $doc_file_root" . ".dox $verbose_sw";
    $sts = system ($cmd);
        ($verbose) && print STDOUT "Cmd is $cmd\n";

    if ( $sts == 0 ) {
        $cmd = "perl " . $path . "Doxy_h_doc_insert.pl -f $hFileName -d $doc_file_root" . ".dox.retagged $verbose_sw";
        $sts = system ($cmd);
            ($verbose) && print STDOUT "Cmd is $cmd\n";
        if ( $sts == 0 ) {
            # check for bad characters
            $cmd = "wc " . $hFileName . ".retagged";
            system ($cmd);
                ($verbose) && print STDOUT "Cmd is $cmd\n";
        }
    }
}
if ( $sts ) {
    print STDOUT "$prog ERROR: Command $cmd\n";
    print STDOUT "    FAILED\n";
}
######################################
##           Subroutines            ##
######################################
sub usage {
local $usage_done = 0;
local $ok_to_print = 0;

 print "$prog -f h_file -d doc_file -v\n\n";
   
 open(INFILE,"<$prog") 
 or die "Unable to open input file $prog";
 
 while (( ! $usage_done ) && ( $_ = <INFILE>)) {
    if ( $_ =~ /^#+\s*Usage Info:/ ) {
        $ok_to_print = 1;
        }
    elsif (( $ok_to_print ) && ( $_ =~ /^\s*}/ )) {
        $ok_to_print = 0;
        $usage_done = 1;
        }
    if ( $ok_to_print ) {
        s/^#+//;
        print STDOUT "$_";
        }
    }

  close(FILEIN);

##  Usage Info:
##
##  $prog -f h_file -d doc_file -v
##
##  This program uses 3 Perl scripts to take documentation content from
##  an html file and insert it as Doxygen content into a .h header file.
##  
##  The result file is the header_filename.h.retagged, the original .h
##  file is not over-written. Intermediary files docfile.dox and 
##  docfile.dox.retagged are also created.
##
##    -f h_file  Header file to have Doxygen content inserted into.
##    
##    -d doc_file   HTML file to parse for documentation content. The content is
##           is expected to follow specific rules as defined in
##           http://pdeng.ltx.com/projects/UTL/Worksheets/UTL_API_Documentation.pdf
##           
##    -verbose    Prints a lot of output, meant for script debug, not
##           otherwise useful.
##
##    -help  Print this message
##
##  The steps for inserting Doxygen content into a .h file are:
##  
##  1. Create documentation source that conforms to the rules. A Word 
##     template is available at 
##     http://pdeng.ltx.com/projects/UTL/Worksheets/SyntaxDocTemplate.doc
##
##  2. Save the Word document as filtered HTML.
##  
##  3. FTP the HTML file to a UNIX machine, and run dos2unix on it.
##  
##  4. Run this script.
##  
##  5. On the header_filename.h.retagged file that results, add any
##     required Doxygen grouping info by hand.
##     
##  6. Replace the header_filename.h file with the header_filename.h.retagged
##
   
}

sub Get_prog_and_path {
local $slash_index;

    $slash_index = index($0, "/", -1);
    
    if ($slash_index > 0) {
        $path = substr($0, 0, $slash_index + 1);
        $prog = substr($0, $slash_index+1);
        }
    else {
        $prog = $0;
        $path = "";
        }
    ($verbose) && print STDOUT "Found $path $prog\n";
}
