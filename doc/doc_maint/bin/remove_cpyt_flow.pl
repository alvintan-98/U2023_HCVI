#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] -m[if] <file name> [ -v[erbose] ]

 This specialized script is intended to remove an unintended empty
 copyright text flow that appears in the MIF documents. This script also
 renames bogus paratag CellBody-Indent-Hanging.

 The result is a new MIF file, named <file name>.retagged

 -mif     The MIF file to be reviewed
 -verbose Print a lot
 
"  
}

my $got_file=0;
my $verbose = 0;
my $in_filename;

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
my $flow_count = 0;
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
    # the bogus copyright flow

    if ( $entry =~ /^\s*<TextFlow\s*$/ ) {
        $prior_line = $entry;
        $entry = <FILEIN>;
        if ( $entry =~ /^\s*<TFTag `Copyright'>\s*$/ ) {
                # found a match to the flow to be deleted
                ($verbose) && print STDOUT "found flow to delete \n";
                $ok_to_print = 0; #prevent printing for one line
                # eat the declaration
                $flow_count++;
                while ( $entry !~ /^\s*> # end of TextFlow\s*$/ ) {
                    $entry = <FILEIN>;
                    ($verbose) && print STDOUT "    eating  $entry";
                    }
                }

        else {
            # no match, print to account for the look-ahead
            print FILEOUT "$prior_line";
            }
        }
        
    elsif ( $entry =~ /`CellBody-Indent-Hanging'/ ) {
        $entry =~ s/CellBody-Indent-Hanging/CellBody-Indent-Bullet/;
        $tag_count++;
        }
    
    ( $ok_to_print ) && print FILEOUT "$entry";
    $ok_to_print = 1;

    }



close(FILEIN);
close(FILEOUT);

# Done, now print the results
print STDOUT "$prefix Found and fixed $tag_count bad tags, $flow_count bad flow \n";

exit $tag_count+$flow_count;
########################################################################

sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
}

