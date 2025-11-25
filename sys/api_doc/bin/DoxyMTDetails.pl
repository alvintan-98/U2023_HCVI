#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] -f[ile] <file name> [ -v[erbose] ]

 This specialized script is intended to clean up 
 Doxygen output. It is meant remove sections labeled
 \"Detailed Description\" which have no content. This is to work-around 
 https://bugzilla.gnome.org/show_bug.cgi?id=692887
 
 The output file is the input_file.filtered

 -file    The file to be cleaned up
 -verbose Print a lot
 
"  
}

my $got_file=0;
my $verbose = 0;
my $in_filename;

# parse the arguments
while (@ARGV){
    $arg = shift (@ARGV);
    
    if ($arg =~ /-f(ile)?/ ) {
        if (@ARGV) {
            $in_filename=shift (@ARGV);
            $got_file = 1;
            }
        else {
            $error_msg = "Error! File name argument missing";
            &Bailout;
            }            
        }
    
    elsif ($arg =~ /-v(erbose)?/) {
        $verbose = 1;
        }
    
        
    # if it's a request for help then print it
    elsif ($arg =~ /^(-h(elp)?)|(-\?)$/ ) {
        $error_msg = "";
        $where_out = "STDOUT";
        &Usage;
        exit 0;
        }
        
    # otherwise the argument is unrecognized, bail out
    else {
        $error_msg = "Error! Unrecognized argument $arg";
        &Bailout;
        }
    }
        
########################################################################
my $ok_to_print = 0;
my $entry = "";
my $prior_line = "";
my $caught = 0;

my $FILEIN;
my $FILEOUT;
my $prefix = "\nFile $in_filename :";


&File_open;

while ( $entry = <FILEIN> ) {
    # copy input file content to output file, while looking for
    # the stuff to omit or change
    
	&Look_for_detail_section;
    
    &Print_prior_line_to_file;
    $prior_line = $entry;

    }
    
&Print_prior_line_to_file;


close(FILEIN);
close(FILEOUT);

(( ! $caught )) && unlink("$in_filename.filtered"); 

exit $caught;
########################################################################

sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
    }

sub Print_prior_line_to_file {
    if (( $ok_to_print ) && ($prior_line)) {
        print FILEOUT "$prior_line";
        }
    $ok_to_print = 1;
    }

sub File_open {
    if ($got_file) {
        open(FILEIN, "<$in_filename")  || die "$0 ERROR!: Could not open file for reading\n    $in_filename,\n   - quitting\n";

        open(FILEOUT, ">$in_filename.filtered")  || die "$0 ERROR!: Could not open file for writing\n    $in_filename.filtered,\n   - quitting\n";
        select FILEOUT;
        }
    else {
        $error_msg = "Error! File not specified";
        &Bailout;
        }
    }

sub Look_for_detail_section{
#<a name="details" id="details"></a><h2 class="groupheader">Detailed Description</h2>

    if (($prior_line =~ /^\s*<a name=\"details\" id=\"details\"><\/a><h2 class=\"groupheader\">Detailed Description<\/h2>\s*$/ ) 
        && (($entry =~ /^\s*<h2 class=\"groupheader\">Function Documentation<\/h2>\s*$/ )
             || ($entry =~ /^\s*<h2 class=\"groupheader\">Enumeration Type Documentation<\/h2>\s*$/ )
             || ($entry =~ /^\s*<\/div><!-- contents -->\s*$/))) {
        $ok_to_print = 0;
        ++$caught;
        }

}
