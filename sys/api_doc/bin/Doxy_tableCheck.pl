#!/usr/bin/perl

######################################
##   External Module Declarations   ##
######################################
use File::Find;
use Getopt::Std;

######################################
##  Process Command Line Arguments  ##
######################################
my $argc = $#ARGV;
getopts('f:o:hv');
 
my $FileName        = $opt_f;
my $OutputFile      = $opt_o;
my $Help            = $opt_h;
my $verbose         = $opt_v;

if ($argc < 0 || $Help || !$FileName) {
   &usage;
   exit;
}

my $row_count = 0;
my $header_count = 0;
my $line_prev = "";
my $OKtoPrint = 1;

######################################
##             Main Body            ##
######################################
($verbose) && print "starting\n";
my $err_count = 0;
&open_input_file;
($verbose) && print "file open\n";
&open_output_file;
($verbose) && print "file open\n";
&check_tables;
($verbose) && print "done\n";
exit abs($err_count);

######################################
##           Subroutines            ##
######################################
sub usage {
   print "Usage: Doxy_tableCheck -f infile [-v] [-o outfile]\n";
   print "\n Checks that each table has the same number of columns in each row as it has in the heading.\n";
   print "\n By default it just checks each table and issues an error. If an output file is supplied, the script tries to fix the errors by copying or deleting lines to correct the count.\n";
   print "-f input file name\n";
   print "-o output file name, if you want the script to attempt to fix the errors.\n";   
   print "-v verbose\n";
}

sub open_input_file {
   if ($FileName) {
   	  ($verbose) && print "Opening file $FileName\n";
      open(INFILE,"<$FileName") 
          or die "Unable to open input file '$FileName'\n";
      ($verbose) && print "file $FileName open\n";
   }
   else { 
       print "Is file name $FileName empty?\n";
       }
}


sub open_output_file {
   if ($OutputFile) {
   	  ($verbose) && print "Opening file $OutputFile\n";
      open(OUTFILE,">$OutputFile") 
          or die "Unable to open output file '$OutputFile'\n";
      ($verbose) && print "file $OutputFile open\n";
   }
}

sub FixTable {
# can try to fix an error by copying the previous line
# or preventing a line from printing.
if ($OutputFile) {
	if ($header_count > $row_count) {
    	for ( $i = 0; $i < ($header_count - $row_count); $i++) {
        	print OUTFILE $line_prev;
      		($verbose) && print "adding a line\n";
        }
	}
    elsif ($header_count < $row_count) {
    	$OKtoPrint = 0;
      	($verbose) && print "preventing a line\n";
        }
    }
}


sub check_tables {
   my $in_table = 0;
   my $in_row = 0;
   my $line_count = 0;
   my $line_started = 0;
   my $cell_started = 0;
   my $line = "";
   $OKtoPrint = 1;
   ($verbose) && print "line $line_count\n";
   while (<INFILE>) {
      $line_prev = $line;
      $line = $_;
   	  $line_count++;
      ($verbose) && print "line $line_count\n";
      if ($line =~ /\@starttable/) { # found table start
      	 $in_table = 1;
         $header_count = 0;
         ($verbose) && print "line $line_count, found starttable\n";
      }
      elsif (($in_table) && ($line =~ /\@endtable/)) {        # found end of table
      	 $in_table = 0;
         ($verbose) && print "line $line_count, found endtable\n";
      }
      elsif (($in_table) && ($line =~ /\@startrow/)) {        # found beginning of table row
         $in_row = 1;
         $row_count = 0;
   		 $line_started = 0;
         $cell_started = 0;
         ($verbose) && print "line $line_count, found startrow\n";
      }
      elsif (($in_table) && ($in_row) && ($line =~ /\@endrow/)) {          # found end of table row
         $in_row = 0;
         ($verbose) && print "line $line_count, found endrow\n";
         if ( $header_count == 0 ) {
         	$header_count = $row_count;
         	($verbose) && print "line $line_count, setting header_count to $row_count\n";
            }
         elsif ( $header_count != $row_count) {
         	# found error
            $err_count++;
            print "found error on line $line_count, expected $header_count rows, found $row_count rows\n";
            &FixTable;
            } else {
            ($verbose) && print "found match $header_count rows, $row_count rows on line $line_count\n";
         }
      }
      elsif (($in_table) && ($in_row)) {         # found row to count

        $line =~ s/\\\{/_/g;  # handle cases where an escaped open brace is within the row
        $line =~ s/\\\}/_/g;  # same for close brace

        if (( $line =~ /\{/) && ( $line !~ /\}/) && (! $cell_started)) {
            $line_started = 1;
            }
        elsif (( $line =~ /\@startcell/) && ( $line !~ /\@endcell/)) {
            $cell_started = 1;
            }
        elsif ((( $line =~ /\{/) && ( $line =~ /\}/) && (! $cell_started)) ||
               (( $line_started) && (! $cell_started) && ( $line =~ /\}/)) ||
               (( $cell_started) && ( $line =~ /\@endcell/)) ||
               (( ! $line_started) && (! $cell_started) && ($line !~ /^\s*$/))) {
      		$row_count++;
        	$line_started = 0;
         	$cell_started = 0;
        	($verbose) && print "line $line_count, found row to count: $row_count\n";
        }
      }
      if (( $OutputFile ) && ( $OKtoPrint )) {
      		print OUTFILE $line_prev;
        }
      else {
      		($verbose) && print "line $line_count not printed\n";
        	$OKtoPrint = 1;
        }
   }
   close(INFILE);
   if ($OutputFile) {
        print OUTFILE $line;
        close(OUTFILE); 
   }   
}
