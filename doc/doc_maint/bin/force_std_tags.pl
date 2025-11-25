#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] -m[if] <file name> -s[td_tags]  <tag file name> [ -v[erbose] ]

 This specialized script is intended to remove the file paragraph tag
 definitions and replace them with the standard ones in MIF
 documents.

 The result is a new MIF file, named <file name>.retagged

 -mif     The MIF file to be retagged
 
 -std_tags  File of standard paragraph tags
 
 -verbose Print a lot
 
"  
}

my $got_file=0;
my $verbose = 0;
my $in_filename;
my $std_tags="/vobs/doc/doc_maint/bin/std_tags.mif";
#my $got_std_file = 1;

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
    
        
    elsif ($arg =~ /-s(td_tags)?/ ) {
        if (@ARGV) {
            $std_tags=shift (@ARGV);
  #          $got_std_file = 1;
            }
        else {
            $error_msg = "Error! Tag File name argument missing";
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
my $tags_found = 0;
my $ok_to_print = 1;

my $FILEIN;
my $TAGSIN;
my $FILEOUT;

open(TAGSIN, "<$std_tags")  || die "ERROR!: Could not open file for reading\n    $std_tags,\n   - quitting\n";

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
    # the bogus tag section

    if (( ! $tags_found ) && ( $entry =~ /^\s*<PgfCatalog\s*$/ )) {
        # eat the declaration
        $tags_found++;
        $ok_to_print = 0;
        while ( $entry !~ /^\s*> # end of PgfCatalog\s*$/ ) {
            $entry = <FILEIN>;
            ($verbose) && print STDOUT "    eating  $entry";
            }
        
        # substitute the tags from the standard file
        while ( $entry = <TAGSIN> ) {
            print FILEOUT "$entry";
            }
        ($verbose) && print STDOUT "    done adding std tags \n";
        close(TAGSIN);
        }
    
    ( $ok_to_print ) && print FILEOUT "$entry";
    $ok_to_print = 1;

    }



close(FILEIN);
close(FILEOUT);

# Done, now print the results
if ($tags_found) {
    print STDOUT "$prefix Found and fixed tag tags \n";
    exit 0;
    }
else {
    print STDOUT "$prefix tags not Found  \n";
    exit 1;
    }

########################################################################

sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
}

