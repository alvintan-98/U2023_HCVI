#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] -m[if] <file name> [ -v[erbose] ] -f[ont] <font_name>

 This specialized script is intended to remove any instances of a font
 specification that can appear in the MIF documents. Unintended fonts
 might include 'Default Paragraph Font', for example.

 The result is a new MIF file, named <file name>.retagged

 -mif  <file name>    The MIF file to be reviewed
 
 -font <font_name>    The name of the font to remove, enclosed in 
                      quotes if it has spaces
 
 -verbose               Print a lot
 
"  
}

my $got_file=0;
my $verbose = 0;
my $in_filename;
my $fontname;

# parse the arguments
while (@ARGV){
    $arg = shift (@ARGV);
    
    if ($arg =~ /-m(if)?/ ) {
        if (@ARGV) {
            $in_filename=shift (@ARGV);
            $got_file = 1;
            }
        else {
            $error_msg = "Error! File name argument missing";
            &Bailout;
            }            
        }
    
    elsif ($arg =~ /-f(low)?/ ) {
        if (@ARGV) {
            $fontname=shift (@ARGV);
            }
        else {
            $error_msg = "Error! Text font name argument missing";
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
my $filename;
my @line_tokens;
my $ok_to_print = 1;
my $font_count = 0;
my $tag_count = 0;

my $FILEIN;
my $FILEOUT;


if ($got_file) {
    open(FILEIN, "<$in_filename")  || die "ERROR!: Could not open file for reading\n    $filename,\n   - quitting\n";

    open(FILEOUT, ">$in_filename.retagged")  || die "ERROR!: Could not open file for writing\n    $filename.retagged,\n   - quitting\n";
    select FILEOUT;
    }
else {
    $error_msg = "Error! File not specified";
    &Bailout;
    }

my $prefix = "\nFile $in_filename :";

while ( $entry = <FILEIN> ) {
    # copy input file content to output file, while looking for
    # the bogus font

    if ( $entry =~ /^\s*<Font\s*$/ ) {
        $prior_line = $entry;
        $entry = <FILEIN>;
        if ( $entry =~ /^\s*<FTag `$fontname'>\s*$/ ) {
                # found a match to the font to be deleted
                ($verbose) && print STDOUT "found font to delete \n";
                $ok_to_print = 0; #prevent printing for one line
                # eat the declaration
                $font_count++;
                while ( $entry !~ /^\s*> # end of Font\s*$/ ) {
                    $entry = <FILEIN>;
                    ($verbose) && print STDOUT "    eating  $entry";
                    }
                }

        else {
            # no match, print to account for the look-ahead
            print FILEOUT "$prior_line";
            }
        }
            
    ( $ok_to_print ) && print FILEOUT "$entry";
    $ok_to_print = 1;

    }



close(FILEIN);
close(FILEOUT);

# Done, now print the results
print STDOUT "$prefix Found and removed $font_count bad font $fontname \n";

exit $font_count;
########################################################################

sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
}

