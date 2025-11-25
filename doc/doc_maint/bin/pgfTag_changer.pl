#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] -m[if] <file name> [ -v[erbose] ] [-p[aramap]] [-c[olormap]] [-f[ontmap]] [-t[ablemap]] [-x[ref]] [-b[inary]

 This script is intended to take a Frame MIF file, and rename the
 paragraph tags, font tags, table tags, and/or color tags from the
 existing name to a new name. The tag names are changed according to a
 map file, which contains text old_name<tab>new_name pairs. At least one
 of the tag map, color map, cross-reference map, table map, or font map
 files must be specified.

 For paragraph tags, if the new tag name ends with ' RFC' (for Remove
 From Catalog) then the catalog definition for the tag  is removed. This
 is to allow multiple old tags to map to a single new tag; removing the
 old tag definition prevents multiple definitions of the new tag in the
 MIF file.

 The program scans the file and revises all MIF tag entries that are
 in the tagmap files. Unknown tags are ignored.
 
 The result is a new MIF file, named <file name>.retagged
 If the binary option is used, the file is converted to .fm

 -mif       The MIF file to be revised
 
 -paramap   The file containing old and new paragraph tag name pairs

 -colormap  The file containing old and new color name pairs

 -fontmap   The file containing old and new font tag pairs
 
 -tablemap  The file containing old and new table tag pairs
 
 -xrefmap   The file containing old and new cross-reference tag pairs
 
 -binary    Convert the retagged MIF file to a .fm binary file
" 
}

my $got_file=0;
my $got_map_file=0;
my $got_color_file=0;
my $got_font_file=0;
my $got_table_file=0;
my $got_xref_file=0;
my $verbose = 0;
my $in_filename;
my $tagmap;
my $colormap;
my $fontmap;
my $tablemap;
my $xrefmap;
my $binary = 0;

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
    
    elsif ($arg =~ /-p(aramap)?/ ) {
        if (@ARGV) {
            $tagmap=shift (@ARGV);
            $got_map_file = 1;
        }
        else {
            $error_msg = "Error! Tagmap file name argument missing";
            &Bailout;
        }            
    }
        
    elsif ($arg =~ /-t(ablemap)?/ ) {
        if (@ARGV) {
            $tablemap=shift (@ARGV);
            $got_table_file = 1;
        }
        else {
            $error_msg = "Error! Table map file name argument missing";
            &Bailout;
        }            
    }
        
    elsif ($arg =~ /-x(refmap)?/ ) {
        if (@ARGV) {
            $xrefmap=shift (@ARGV);
            $got_xref_file = 1;
        }
        else {
            $error_msg = "Error! xref map file name argument missing";
            &Bailout;
        }            
    }
        
    elsif ($arg =~ /-c(olormap)?/ ) {
        if (@ARGV) {
            $colormap=shift (@ARGV);
            $got_color_file = 1;
        }
        else {
            $error_msg = "Error! Color tag map file name argument missing";
            &Bailout;
        }            
    }
        
     elsif ($arg =~ /-f(ontmap)?/ ) {
        if (@ARGV) {
            $fontmap=shift (@ARGV);
            $got_font_file = 1;
        }
        else {
            $error_msg = "Error! Font tag map file name argument missing";
            &Bailout;
        }            
    }
        
    elsif ($arg =~ /-b(inary)?/) {
        $binary = 1;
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
my %tag_map;
my %color_map;
my %font_map;
my %table_map;
my %xref_map;
my @line_tokens;

my $FILEIN;
my $FILEOUT;

if ($got_map_file) {
    open(FILEIN, "<$tagmap")  || die "ERROR!: Could not open file for reading\n    $tagmap,\n   - quitting\n";

    while ( $entry = <FILEIN> ) {
        chomp($entry);
        if ($entry) {
            @line_tokens = split '\t', $entry;
            $tag_map{$line_tokens[0]} = $line_tokens[1];
            ($verbose) && print STDOUT "$line_tokens[0] maps to $tag_map{$line_tokens[0]}\n";
            }
    }
    close(FILEIN);
}

if ($got_table_file) {
    open(FILEIN, "<$tablemap")  || die "ERROR!: Could not open file for reading\n    $tablemap,\n   - quitting\n";

    while ( $entry = <FILEIN> ) {
        chomp($entry);
        if ($entry) {
            @line_tokens = split '\t', $entry;
            $table_map{$line_tokens[0]} = $line_tokens[1];
            ($verbose) && print STDOUT "$line_tokens[0] maps to $table_map{$line_tokens[0]}\n";
            }
    }
    close(FILEIN);
}

if ($got_xref_file) {
    open(FILEIN, "<$xrefmap")  || die "ERROR!: Could not open file for reading\n    $xrefmap,\n   - quitting\n";

    while ( $entry = <FILEIN> ) {
        chomp($entry);
        if ($entry) {
            @line_tokens = split '\t', $entry;
            $xref_map{$line_tokens[0]} = $line_tokens[1];
            ($verbose) && print STDOUT "$line_tokens[0] maps to $xref_map{$line_tokens[0]}\n";
            }
    }
    close(FILEIN);
}

if ($got_font_file) {
    open(FILEIN, "<$fontmap")  || die "ERROR!: Could not open file for reading\n    $fontmap,\n   - quitting\n";

    while ( $entry = <FILEIN> ) {
        chomp($entry);
        if ($entry) {
            @line_tokens = split '\t', $entry;
            #($verbose) && print STDOUT "$line_tokens[0] : $line_tokens[1]\n";
            $font_map{$line_tokens[0]} = $line_tokens[1];
            ($verbose) && print STDOUT "$line_tokens[0] maps to $font_map{$line_tokens[0]}\n";
        }
    }
    close(FILEIN);
}

if ($got_color_file) {
    open(FILEIN, "<$colormap")  || die "ERROR!: Could not open file for reading\n    $colormap,\n   - quitting\n";

    while ( $entry = <FILEIN> ) {
        chomp($entry);
        if ($entry) {
            @line_tokens = split '\t', $entry;
            #($verbose) && print STDOUT "$line_tokens[0] : $line_tokens[1]\n";
            $color_map{$line_tokens[0]} = $line_tokens[1];
            ($verbose) && print STDOUT "$line_tokens[0] maps to $color_map{$line_tokens[0]}\n";
        }
    }
    close(FILEIN);
}

if (!($got_map_file) && !($got_color_file) && !($got_font_file) && \
       !($got_table_file) && !($got_xref_file)) {
    $error_msg = "Error! Neither Color, Table, Font, Cross-Reference, nor Paragraph Tag Map File specified";
    &Bailout;
}

if ($got_file) {
    open(FILEIN, "<$in_filename")  || die "ERROR!: Could not open file for reading\n    $filename,\n   - quitting\n";
    
    open(FILEOUT, ">$in_filename.retagged")  || die "ERROR!: Could not open file for writing\n    $filename.renumbered,\n   - quitting\n";
    select FILEOUT;
}
else {
    $error_msg = "Error! File not specified";
    &Bailout;
}

# go through whole file looking for paragraph tags
# making the tag updates.

my $tag_rewrite;
my $char_offset;
my $found_pgf_catalog = 0;
my $done_pgf_catalog = 0;
my $prior_line;
my $ok_to_print = 1;
my @xref_tag_list;

while ( $entry = <FILEIN> ) {
    # copy input file content to output file, while looking for
    # paragraph and other tags

    if ($got_map_file)  {   
        # figure out if we are within the paragraph catalog definition
        if ((! $found_pgf_catalog ) && ( $entry =~ /^\s*<PgfCatalog\s*$/ )) {
            $found_pgf_catalog = 1;
            ($verbose) && print STDOUT "found start of PgfCatalog \n";
            }
        elsif ((! $done_pgf_catalog ) && ( $entry =~ /^\s*> # end of PgfCatalog\s*$/ )) {
            $done_pgf_catalog = 1;
            ($verbose) && print STDOUT "found end of PgfCatalog \n";
            }

        # If we are in the paragraph catalog, and if the entry has 
        # RFC for remove from catalog, then we cause the catalog entry to not be printed
        if (( $found_pgf_catalog ) && (! $done_pgf_catalog ) && ( $entry =~ /^\s*<Pgf\s*$/ )) {
            $prior_line = $entry;
            $entry = <FILEIN>;
            if ( $entry =~ /^\s*<PgfTag/ ) {
                # found the beginning of a paragraph tag
                $this_tag = substr($entry, index($entry, "`")+1, -3);
                ($verbose) && print STDOUT "found paragraph tag name $this_tag \n";
                if (( $tag_map{$this_tag} )  && ( $tag_map{$this_tag} =~ / RFC$/ )){
                    # found a match to a paragraph to be uncatalogged
                    ($verbose) && print STDOUT "found paragraph tag $this_tag to delete \n";
                    $ok_to_print = 0; #prevent printing for one line
                    # eat the paragraph declaration
                    while ( $entry !~ /^\s*> # end of Pgf\s*$/ ) {
                        $entry = <FILEIN>;
                        ($verbose) && print STDOUT "    eating  $entry";
                        }

                    # remove the " RFC" suffix from tag map name
                    $tag_map{$this_tag} = substr($tag_map{$this_tag}, 0, -4);
                    ($verbose) && print STDOUT "new paragraph tag renamed to $tag_map{$this_tag} \n";
                    }
                else {
                    # no match, print to account for the look-ahead
                    print FILEOUT "$prior_line";
                    $ok_to_print = 1;
                    ($verbose) && print STDOUT "$this_tag no match to paragraph tag to be deleted \n";
                    }
                }
            }
        }
            

    #look for object definitions that use the replaced tags
    if (($got_map_file) && 
       (( $entry =~ /^\s*<PgfTag `/ ) || ( $entry =~ /^\s*<PgfNextTag `/ )
       || ( $entry =~ /^\s*<DeriveTag `/ ))) {
        # found the beginning of a paragraph tag
        $this_tag = substr($entry, index($entry, "`")+1, -3);
        ($verbose) && print STDOUT "found paragraph tag name $this_tag \n";

        if ( $tag_map{$this_tag} ) {
            # found a match to a tag to be replaced
            ($verbose) && print STDOUT "Found entry to change: $entry";
            $entry =~ s/$this_tag/$tag_map{$this_tag}/;
            ($verbose) && print STDOUT "$this_tag goes to $tag_map{$this_tag} \n";
            ($verbose) && print STDOUT "changed it to $entry";
            }
        }
    elsif (($got_map_file) && ( $entry =~ /^\s*<XRefDef .*\[.*\]/ )) {
        # found paragraph tag(s) used in xref definition
        ($verbose) && print STDOUT "found xref def with paragraph tags $entry \n";
        @xref_tag_list = split(",", substr($entry, index($entry, "[")+1, index($entry, "]") - index($entry, "[") -1));
        foreach $this_tag (@xref_tag_list) {
            ($verbose) && print STDOUT "found xref paragraph tag name $this_tag \n";
            if ( $tag_map{$this_tag} ) {
                # found a match to a tag to be replaced
                $entry =~ s/$this_tag/$tag_map{$this_tag}/ ;
                ($verbose) && print STDOUT "XREF $this_tag goes to $tag_map{$this_tag} \n";
                ($verbose) && print STDOUT "changed it to $entry";
                }
            }
        }

    if (($got_font_file) && 
          (( $entry =~ /^\s*<FTag `/ ) || ( $entry =~ /^\s*<XRefDef `/ ))) {

        if ( $entry =~ /^\s*<FTag `/ ) {
            # found the beginning of a font tag
            $this_tag = substr($entry, index($entry, "`")+1, -3);
            ($verbose) && print STDOUT "found font tag name $this_tag \n";
        }
        elsif ( $entry =~ /^\s*<XRefDef `/ ) {
            # found the beginning of a font reference
            $char_offset = index($entry, "`")+2;
            $this_tag = substr($entry, $char_offset, index($entry, "\>") - $char_offset-1);
            ($verbose) && print STDOUT "found font xref tag name $this_tag \n";
        }


        if ( $font_map{$this_tag} ) {
            # found a match to a tag to be replaced
            $entry =~ s/$this_tag/$font_map{$this_tag}/ ;
            ($verbose) && print STDOUT "changed it to $entry";
            }
        }
    elsif (($got_font_file) && ( $entry =~ /<[a-zA-Z -]+\\>/ ) && 
          ( $entry !~ /<PgfNumFormat/ ) && ( $entry !~ /<c\\>/ )) {
        ($verbose) && print STDOUT "found potential font tag name in $entry";
        foreach $this_tag (keys %font_map) {
             $entry =~ s/<$this_tag\\>/<$font_map{$this_tag}\\>/ ;
             }
        ($verbose) && print STDOUT "Now it is                        $entry";
        }
             
        
    if (($got_table_file) && ( $entry =~ /^\s*<TblTag `/ )) {
        # found the beginning of a table tag
        $this_tag = substr($entry, index($entry, "`")+1, -3);
        ($verbose) && print STDOUT "found table tag name $this_tag \n";

        if ( $table_map{$this_tag} ) {
            # found a match to a tag to be replaced
            $entry =~ s/$this_tag/$table_map{$this_tag}/ ;
            ($verbose) && print STDOUT "changed it to $entry";
            }
        }
        
    if (($got_xref_file) && ( $entry =~ /^\s*<XRefName `/ )) {
        # found the beginning of an xref tag
        $this_tag = substr($entry, index($entry, "`")+1, -3);
        ($verbose) && print STDOUT "found xref tag name $this_tag \n";

        if ( $xref_map{$this_tag} ) {
            # found a match to a tag to be replaced
            $entry =~ s/$this_tag/$xref_map{$this_tag}/ ;
            ($verbose) && print STDOUT "changed it to $entry";
            }
        }
        
    if (($got_color_file) && 
          (( $entry =~ /^\s*<Color[A-Z][A-Za-z]* `/ ) || ( $entry =~ /^\s*<[A-Z][A-Za-z]*Color `/ ))) {
        # found the beginning of a color tag or color reference
        $this_tag = substr($entry, index($entry, "`")+1, -3);
        ($verbose) && print STDOUT "found color tag name $this_tag \n";

        if ( $color_map{$this_tag} ) {
            # found a match to a tag to be replaced
            $entry =~ s/$this_tag/$color_map{$this_tag}/ ;
            ($verbose) && print STDOUT "changed it to $entry";
            }
        }
        
    
    ( $ok_to_print ) && print FILEOUT "$entry";
    $ok_to_print = 1;
}

close(FILEOUT);
close(FILEIN);

if ($binary) {
    #Convert the ASCII MIF file back to .fm format using fmbatch:
    my $BATCHFILE;
    my $fm_file;
    
    if ( $in_filename =~ /.fm$/ ) {
        $fm_file = $in_filename;
        }
    elsif ( $in_filename =~ /.mif$/ ) {
        $fm_file = substr($in_filename, 0, -4).".fm";
        }
    else {
        $fm_file = $in_filename.".fm";
        }
        
    ($verbose) && print STDOUT "will convert MIF file $in_filename.retagged to .fm file $fm_file \n";
    open(BATCHFILE, ">temp_fmbatch_file") || die "ERROR!: Could not open file for writing\n    temp_fmbatch_file,\n   - quitting\n";
    print BATCHFILE "Open $in_filename.retagged\n";
    print BATCHFILE "SaveAs d $in_filename.retagged $fm_file\n";
    print BATCHFILE "Quit\n";
    close(BATCHFILE);
    system ("/opt/LTXframe5.5.3/bin/fmbatch temp_fmbatch_file") == 0
        or die "ERROR!: fmbatch conversion command did not execute correctly - quitting\n";
#    unlink "temp_fmbatch_file";
#    unlink "$filename.retagged";
}

########################################################################

sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
}
