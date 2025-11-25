#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] -m[if] <file name>  -n[one] | -f[ont_file] [ -v[erbose] ]

 This specialized script is intended to replace the font
 definitions in the MIF file. It replaces the whole catalog.

 The result is a new MIF file, named <file name>.retagged

 -mif           The MIF file to be reviewed
 -font_file    The file of font definitions to use instead
 -none          Don't replace the catalog, just remove it
 -verbose       Print a lot
 
"  
}

my $got_file=0;
my $verbose = 0;
my $in_filename;
my $std_fonts;
my $replace = 1;
my $got_font_file=0;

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
            $std_fonts=shift (@ARGV);
            $got_font_file = 1;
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
my $fonts_found = 0;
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

($verbose) && print STDOUT "replace is $replace got_font_file is $got_font_file std_fonts is $std_fonts\n";

if ( ($replace ) && ($got_font_file)) {
    open(FONTSIN, "<$std_fonts")  || die "ERROR!: Could not open file for reading\n    $std_fonts,\n   - quitting\n";
    }
elsif ($replace ){
    $error_msg = "Error! Font catalog file not specified";
    &Bailout;
    }

my $prefix = "\nFile $in_filename :";

while ( $entry = <FILEIN> ) {
    # copy input file content to output file, while looking for
    # the bogus font section

    if (( ! $fonts_found ) && ( $entry =~ /^\s*<FontCatalog\s*$/ )) {
        # eat the declaration
        $fonts_found++;
        $ok_to_print = 0;
        while ( $entry !~ /^\s*> # end of FontCatalog\s*$/ ) {
            $entry = <FILEIN>;
            ($verbose) && print STDOUT "    eating  $entry";
            }
        
        if ( $replace ) {
            # substitute the fonts from the standard file
            while ( $entry = <FONTSIN> ) {
                print FILEOUT "$entry";
                }
            ($verbose) && print STDOUT "    done adding std fonts \n";
            close(FONTSIN);
            }
        }
    
    ( $ok_to_print ) && print FILEOUT "$entry";
    $ok_to_print = 1;

    }



close(FILEIN);
close(FILEOUT);

# Done, now print the results
if ($fonts_found) {
    print STDOUT "$prefix Found and fixed font tags \n";
    exit 0;
    }
else {
    print STDOUT "$prefix fonts not Found  \n";
    exit 1;
    }

########################################################################

sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
}

