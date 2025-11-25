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
getopts('f:h:o:');
 
$FileName        = $opt_f;
$Help            = $opt_h;
$OutFileName     = $opt_o;

if ($argc < 0 || $Help || !$FileName) {
   &usage;
   exit;
}

my %pinNames;
my %pinListNames;
my $pinListList;
my $pinNamesList;
######################################
##             Main Body            ##
######################################
&open_input_file;
&open_output_file;
&get_pin_lists;
&get_examples;
exit 0;

######################################
##           Subroutines            ##
######################################
sub usage {
   print "Usage: $0 -f infile [-o outfile]\n"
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

sub get_examples {
   $in_code = 0;
   $in_synopsis = 0;
   $line_no = 0;
   print "#include \<Unison.h\>\n";
   print "\n";
   print "void CodeExamples () {\n";
   if ($pinListList) {
       print "PinML $pinListList;\n";
   }
       
   if ($pinNamesList) {
       print "PinM $pinNamesList;\n";
   }
       
   seek(INFILE, 0, 0);
   while (<INFILE>) {
      $line_no++;
      if ($_ =~ /^\s*\@endcode/) { # out of code example
          print "\n";
          $in_code = 0; }       
      elsif ($_ =~ /^\s*\@code/) { # in code example
          $code_start = $line_no+1;
          print "// line # $code_start\n";
          $in_code = 1;
          $in_synopsis = 0; }
      elsif ($_ =~ /^\s*\@par Synopsis/) { # in synopsis
          $in_synopsis = 1; }
      elsif ($_ =~ /^\s*\@/) { # not in synopsis
          $in_synopsis = 0; }
      elsif ($in_code) {
         s|\.\.\.| |g;
         print $_; }
      elsif ($in_synopsis) {
         print "//".$_; }
   }
   print "} // end CodeExamples\n";
}

sub get_pin_lists () {
   seek(INFILE, 0, 0);
   while (<INFILE>) {
      if ($_ =~ /^\s*\@endcode/) { # out of code example
          $in_code = 0; }       
      elsif ($_ =~ /^\s*\@code/) { # in code example
          $in_code = 1;
          $in_synopsis = 0; }
      elsif ($in_code) {
          if ($_ =~ /\(.*[Pp]in/ ) {
              @temp = split /\(/;
              $_ = $temp[1];
              @temp = split /\)/;
              $_ = $temp[0];
              s|\,| |g;
              s|;| |g;
              s|\[| |g;
              s|\]| |g;
              s|\+| |g;
              s|\-| |g;
              s|\.| |g;
              s|\!| |g;
              @temp = split / /;
              foreach $token (@temp) {
                  if ($token =~ /[Pp]in/) {
                      if ($token =~ /[Pp]ins/) {
                          $pinListNames{$token} = 1; }
                       else {
                          $pinNames{$token} = 1; 
                       }
                    }
                }
            }
        }
    }
    $pinListList = join(", ", keys(%pinListNames));
    $pinNamesList = join(", ", keys(%pinNames));
}
