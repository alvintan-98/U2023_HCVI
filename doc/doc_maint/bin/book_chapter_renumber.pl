#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] -f[ile] <file name> [ -v[erbose] ] -o[verride]

 This script is intended to take a Frame book file, and renumber the
 chapters in the book component setups so that they are numbered
 correctly in sequence. The script assumes that if the filename has a
 .book suffix, that the file is a normal binary Frame book file, and
 converts it to MIF for processing, and converts it back afterwards.
 Otherwise, it assumes the file is already MIF, and leaves the result
 file in MIF. If MIF, the output file has the same name as the input
 file, except with .renumbered appended to the name. If it is a .book
 file, the original file is replaced.
 
 The chapter number change also forces each chapter to start on the
 right side page, and restart the numbering for the chapter at 1.

  NB: Running this script will cause the printer destination setup for
 the file to be reverted to Printer _default. For most books in the doc
 set, the setting should be 'Single PDF File'. Be sure to fix this in
 Frame before checking in the file. To check and change it,  
 use File -> Print ... -> Print... -> Destination -> Save Settings Only
 
 This script will check for the use of chapter concatenation, the
 unusual case where a chapter consists of more than one file. It does
 this by looking for consecutive matching chapter number prefixes. The
 script will bail out if it finds matching chapter prefixes rather than
 screw up the chapter concatenation. These books need to be renumbered
 by hand, but the MIF file created by the script can still be used to do
 this.
 
 The -override switch allows this last checking to be ignored.

" 
}

my $got_file=0;
my $verbose = 0;
my $book_not_mif = 0;
my $in_filename;
my $override = 0;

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
    
    elsif ($arg =~ /-o(verride)?/) {
        $override = 1;
    }
    
    # if it's a request for help then print it
    elsif ($arg =~ /^(-h(elp)?)|(-\?)$/ ) {
        $error_msg = "";
        $where_out = "STDOUT";
        &Usage;
        exit 0;
    }
        
    #otherwise the argument is unrecognized, bail out
    else {
        $error_msg = "Error! Unrecognized argument $arg";
        &Bailout;
    }
}
        
########################################################################
my $filename;

if ($got_file) {
    #Is the file a book file?
    if ( $in_filename =~ /\.book$/ ) {
        # If so, convert the .book file to MIF format using fmbatch
        $book_not_mif = 1;
        ($verbose) && print STDOUT "book file found, not MIF.\n";
        open(BATCHFILE, ">temp_fmbatch_file") || die "ERROR!: Could not open file for writing\n    temp_fmbatch_file,\n   - quitting\n";
        my @book_name_prefix = split /\.book/, $in_filename;
        my $mif_filename = $book_name_prefix[0].".mif";
        ($verbose) && print STDOUT "will convert to MIF file $mif_filename.\n";
        print BATCHFILE "Open $in_filename\n";
        print BATCHFILE "SaveAs m $in_filename $mif_filename\n";
        print BATCHFILE "Quit\n";
        close(BATCHFILE);
        system ("/opt/LTXframe5.5.3/bin/fmbatch temp_fmbatch_file") == 0
            or die "ERROR!: fmbatch conversion command did not execute correctly - quitting\n";
        unlink "temp_fmbatch_file";
        $filename = $mif_filename;
    }
    else {
        # filename does not have a .book suffix, we assume it is already MIF:
        $filename = $in_filename;
    }
    
    open(FILEIN, "<$filename")  || die "ERROR!: Could not open file for reading\n    $filename,\n   - quitting\n";
    
    open(FILEOUT, ">$filename.renumbered")  || die "ERROR!: Could not open file for writing\n    $filename.renumbered,\n   - quitting\n";
    select FILEOUT;
}
else {
    $error_msg = "Error! File not specified";
    &Bailout;
}

# go through whole book looking for chapter tags
# go through once to check that chapter concatenation is not in use
# if not, then go through again making the chapter number updates.

my @line_tokens;
my $chapter_prior = "";

while ( $entry = <FILEIN> ) {
    if ( $entry =~ /^\s*<BookComponent/ ) {
        # found the beginning of a book component
        $entry = <FILEIN>;
        # the first entry should be the chapter filename
        ($verbose) && print STDOUT "$entry"; 
        if ( $entry =~ /^\s*<FileName/ ) {
            #found filename tag as expected
            # is it a file to ignore?
            @line_tokens = split ' ', $entry;
            if (($line_tokens[1] =~ /_cover.fm/) ||
                ($line_tokens[1] =~ /TOC.fm/) ||
                ($line_tokens[1] =~ /LOT.fm/) ||
                ($line_tokens[1] =~ /LOF.fm/)) {
                   
                    ($verbose) && print STDOUT "skipping $line_tokens[1]\n";
            }
            else {
                # this chapter numbering needs to be checked
                ($verbose) && print STDOUT "check number $entry";
                
                # find the numbering tag:
                my $prefix_not_found = 1;
                while (($prefix_not_found) && ( $entry = <FILEIN> )) {
                    ($verbose) && print STDOUT "looking for prefix in $entry";
                    if ( $entry =~ /^\s*<PageNumPrefix/ ) {
                        #test the page number prefix - is it the same as the previous?
                        if (( $entry eq $chapter_prior ) && (! $override)) {
                            ($verbose) && print STDOUT "Found matching chapter prefix $entry\n";
                            close(FILEIN);
                            chop($entry);
                            $error_msg = "Error! Chapter concatenation may be in use ($entry), cannot modify";
                            &Bailout;
                        }
                        else {
                            ($verbose) && print STDOUT "Setting prior to $entry\n";
                            $chapter_prior = $entry; 
                        }
                    }
                    else {
                        ($verbose) && print STDOUT  "$entry";                    
                    }
                }
            }
        }
        else {
            $error_msg = "Error! Filename tag not found as expected in $entry";
            &Bailout;
        }
    } 
}

close(FILEIN);
open(FILEIN, "<$filename")  || die "ERROR!: Could not open file for reading\n    $filename,\n   - quitting\n";

my $chapter_number = 1;

while ( $entry = <FILEIN> ) {
    # copy input file content to output file, while looking for
    # book component (chapter) tags
    print FILEOUT "$entry";

    if ( $entry =~ /^\s*<BookComponent/ ) {
        # found the beginning of a book component
        $entry = <FILEIN>;
        print FILEOUT "$entry";
        # the first entry should be the chapter filename
        ($verbose) && print STDOUT "$entry"; 
        if ( $entry =~ /^\s*<FileName/ ) {
            #found filename tag as expected
            # is it a file to ignore?
            @line_tokens = split ' ', $entry;
            if (($line_tokens[1] =~ /_cover.fm/) ||
                ($line_tokens[1] =~ /TOC.fm/) ||
                ($line_tokens[1] =~ /LOT.fm/) ||
                ($line_tokens[1] =~ /LOF.fm/)) {
                   
                    ($verbose) && print STDOUT "skipping $line_tokens[1]\n";
            }
            else {
                # this chapter needs to be numbered
                ($verbose) && print STDOUT "renumber $entry";
                
                # find the numbering tag:
                my $prefix_not_found = 1;
                while (($prefix_not_found) && ( $entry = <FILEIN> )) {
                    ($verbose) && print STDOUT "looking for prefix in $entry";
                    if ( $entry =~ /^\s*<PageNumPrefix/ ) {
                        #rewrite the page number prefix
                        print FILEOUT " <PageNumPrefix `".$chapter_number."-'>\n";
                        ($verbose) && print STDOUT " <PageNumPrefix `".$chapter_number."-'>\n";
                        $chapter_number++;
                        $prefix_not_found = 0;
                    }
                    elsif ( $entry =~ /^\s*<StartPageSide/ ) {
                        #rewrite the chapter page to start on right
                        print FILEOUT " <StartPageSide StartRightSide>\n";
                        ($verbose) && print STDOUT " <StartPageSide StartRightSide>\n";
                    }
                    elsif ( $entry =~ /^\s*<PageNumbering/ ) {
                        #rewrite the page numbering to restart at one
                        print FILEOUT " <PageNumbering Restart>\n";
                        ($verbose) && print STDOUT " <PageNumbering Restart>\n";
                    }
                    else {
                        print FILEOUT "$entry";                    
                        ($verbose) && print STDOUT  "$entry";                    
                    }
                }
            }
        }
        else {
            $error_msg = "Error! Filename tag not found as expected in $entry";
            &Bailout;
        }
    } 
}

close(FILEOUT);
close(FILEIN);

if ($book_not_mif) {
    #Convert the ASCII MIF file back to .book format using fmbatch:
    ($verbose) && print STDOUT "will convert MIF file $filename.renumbered to .book file $in_filename\n";
    open(BATCHFILE, ">temp_fmbatch_file") || die "ERROR!: Could not open file for writing\n    temp_fmbatch_file,\n   - quitting\n";
    print BATCHFILE "Open $filename.renumbered\n";
    print BATCHFILE "SaveAs d $filename.renumbered $in_filename\n";
    print BATCHFILE "Quit\n";
    close(BATCHFILE);
    system ("/opt/LTXframe5.5.3/bin/fmbatch temp_fmbatch_file") == 0
        or die "ERROR!: fmbatch conversion command did not execute correctly - quitting\n";
    unlink "temp_fmbatch_file";
    unlink "$filename.renumbered";
    unlink "$filename";
}

if ($chapter_number > 1) {
    ($verbose) && print STDOUT "found $chapter_number chapters\n";
    print STDOUT "Don't forget to fix the printer destination setup in the final file!\n\n";
}
else {
    $error_msg = "Error! Did not find any chapter number tags in file!";
    &Bailout;
}
########################################################################

sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
}
