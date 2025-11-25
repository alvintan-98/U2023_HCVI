#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] -m[if] <file name> [ -v[erbose] ]

 This specialized script is intended to remove the cross-reference
 definitions and replace them with the standard onesin the MIF
 documents.

 The result is a new MIF file, named <file name>.retagged

 -mif     The MIF file to be reviewed
 -verbose Print a lot
 
"  
}

my $got_file=0;
my $verbose = 0;
my $in_filename;
my $std_xrefs="/vobs/doc/doc_maint/bin/std_xrefs.mif";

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
my $xrefs_found = 0;
my $ok_to_print = 1;

my $FILEIN;
my $XREFSIN;
my $FILEOUT;

open(XREFSIN, "<$std_xrefs")  || die "ERROR!: Could not open file for reading\n    $std_xrefs,\n   - quitting\n";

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
    # the bogus xref section

    if (( ! $xrefs_found ) && ( $entry =~ /^\s*<XRefFormats\s*$/ )) {
        # eat the declaration
        $xrefs_found++;
        $ok_to_print = 0;
        while ( $entry !~ /^\s*> # end of XRefFormats\s*$/ ) {
            $entry = <FILEIN>;
            ($verbose) && print STDOUT "    eating  $entry";
            }
        
        # substitute the xrefs from the standard file
        while ( $entry = <XREFSIN> ) {
            print FILEOUT "$entry";
            }
        ($verbose) && print STDOUT "    done adding std xres \n";
        close(XREFSIN);
        }
    
    ( $ok_to_print ) && print FILEOUT "$entry";
    $ok_to_print = 1;

    }



close(FILEIN);
close(FILEOUT);

# Done, now print the results
if ($xrefs_found) {
    print STDOUT "$prefix Found and fixed xref tags \n";
    exit 0;
    }
else {
    print STDOUT "$prefix Xrefs not Found  \n";
    exit 1;
    }

########################################################################

sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
}

