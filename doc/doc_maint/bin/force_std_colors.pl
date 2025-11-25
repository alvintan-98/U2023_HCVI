#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] -m[if] <file name>  -n[one] | -c[olor_file] [ -v[erbose] ]

 This specialized script is intended to replace the color
 definitions in the MIF file. It replaces the whole catalog.

 The result is a new MIF file, named <file name>.retagged

 -mif           The MIF file to be reviewed
 -color_file    The file of color definitions to use instead
 -none          Don't replace the catalog, just remove it
 -verbose       Print a lot
 
"  
}

my $got_file=0;
my $verbose = 0;
my $in_filename;
my $std_colors;
my $replace = 1;
my $got_color_file=0;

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
    
        
    elsif ($arg =~ /-c(olor_file)?/ ) {
        if (@ARGV) {
            $std_colors=shift (@ARGV);
            $got_color_file = 1;
            }
        else {
            $error_msg = "Error! File name argument missing";
            &Bailout;
            }            
        }
    
    elsif ($arg =~ /-n(one)?/ ) {
        $replace = 0;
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
my $colors_found = 0;
my $ok_to_print = 1;

my $FILEIN;
my $FILEOUT;
($verbose) && print STDOUT "got_file is $got_file in_filename is $in_filename\n";
if ($got_file) {
    open(FILEIN, "<$in_filename")  || die "ERROR!: Could not open file for reading\n    $in_filename,\n   - quitting\n";

    open(FILEOUT, ">$in_filename.retagged")  || die "ERROR!: Could not open file for writing\n    $filename.retagged,\n   - quitting\n";
    select FILEOUT;
    }
else {
    $error_msg = "Error! File not specified";
    &Bailout;
    }

($verbose) && print STDOUT "replace is $replace got_color_file is $got_color_file std_colors is $std_colors\n";

if ( ($replace ) && ($got_color_file)) {
    open(COLORSIN, "<$std_colors")  || die "ERROR!: Could not open file for reading\n    $std_colors,\n   - quitting\n";
    }
elsif ($replace ){
    $error_msg = "Error! Color catalog file not specified";
    &Bailout;
    }

my $prefix = "\nFile $in_filename :";

while ( $entry = <FILEIN> ) {
    # copy input file content to output file, while looking for
    # the bogus color section

    if (( ! $colors_found ) && ( $entry =~ /^\s*<ColorCatalog\s*$/ )) {
        # eat the declaration
        $colors_found++;
        $ok_to_print = 0;
        while ( $entry !~ /^\s*> # end of ColorCatalog\s*$/ ) {
            $entry = <FILEIN>;
            ($verbose) && print STDOUT "    eating  $entry";
            }
        
        if ( $replace ) {
            # substitute the colors from the standard file
            while ( $entry = <COLORSIN> ) {
                print FILEOUT "$entry";
                }
            ($verbose) && print STDOUT "    done adding std colors \n";
            close(COLORSIN);
            }
        }
    
    ( $ok_to_print ) && print FILEOUT "$entry";
    $ok_to_print = 1;

    }



close(FILEIN);
close(FILEOUT);

# Done, now print the results
if ($colors_found) {
    print STDOUT "$prefix Found and fixed color tags \n";
    exit 0;
    }
else {
    print STDOUT "$prefix colors not Found  \n";
    exit 1;
    }

########################################################################

sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
}

