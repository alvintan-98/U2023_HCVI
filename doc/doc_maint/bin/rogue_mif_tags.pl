#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] -m[if] <file name> [ -v[erbose] ] [-p[aras]] [-c[olors]] [-f[onts]] [-t[ables]] [-x[refs]] [-r[emove]]

 This script is intended to take a Frame MIF file, and find paragraph 
 tags, font tags, cross-reference tags, and/or color tags that are
 non-standard. The script gets the list(s) of standard tags from files
 passed in.

 The script will search for non-standard tags in both the file catalogs
 and in use in the file content. Non-standard tag references are
 reported in the output summary log.

 At least one of the tag, color, xref, table, or font list files must be
 specified.

 -mif     The MIF file to be reviewed
 
 -paras   The file containing standard paragraph tag names

 -colors  The file containing standard color names

 -fonts   The file containing standard font tags
 
 -tables  The file containing standard table tags
 
 -xrefs   The file containing standard cross-reference tags
 
 -remove  If rogue tags are found in the catalog but not used, the tag
          declarations are removed. The result is a new MIF file, named
          <file name>.retagged

"  
}

my $got_file=0;
my $got_tag_file=0;
my $got_table_file=0;
my $got_color_file=0;
my $got_font_file=0;
my $got_xref_file=0;
my $verbose = 0;
my $in_filename;
my $tags;
my $tables;
my $colors;
my $fonts;
my $xrefs;
my $remove = 0;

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
    
    elsif ($arg =~ /-r(emove)?/) {
        $remove = 1;
        }
    
    elsif ($arg =~ /-p(aras)?/ ) {
        if (@ARGV) {
            $tags=shift (@ARGV);
            $got_tag_file = 1;
            }
        else {
            $error_msg = "Error! tags file name argument missing";
            &Bailout;
            }            
        }
        
    elsif ($arg =~ /-t(ables)?/ ) {
        if (@ARGV) {
            $tables=shift (@ARGV);
            $got_table_file = 1;
            }
        else {
            $error_msg = "Error! tables file name argument missing";
            &Bailout;
            }            
        }
        
    elsif ($arg =~ /-x(refs)?/ ) {
        if (@ARGV) {
            $xrefs=shift (@ARGV);
            $got_xref_file = 1;
            }
        else {
            $error_msg = "Error! xrefs file name argument missing";
            &Bailout;
            }            
        }
        
    elsif ($arg =~ /-c(olors)?/ ) {
        if (@ARGV) {
            $colors=shift (@ARGV);
            $got_color_file = 1;
            }
        else {
            $error_msg = "Error! Color tag list file name argument missing";
            &Bailout;
            }            
        }
        
     elsif ($arg =~ /-f(onts)?/ ) {
        if (@ARGV) {
            $fonts=shift (@ARGV);
            $got_font_file = 1;
            }
        else {
            $error_msg = "Error! Font tag list file name argument missing";
            &Bailout;
            }            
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
my %table_map;
my %color_map;
my %font_map;
my %xref_map;
my @line_tokens;

my $FILEIN;
my $FILEOUT;

if ($got_tag_file) {
    open(FILEIN, "<$tags")  || die "ERROR!: Could not open file for reading\n    $tags,\n   - quitting\n";

    while ( $entry = <FILEIN> ) {
        chomp($entry);
        $tag_map{$entry} = 1;
        }
    close(FILEIN);
    }

if ($got_font_file) {
    open(FILEIN, "<$fonts")  || die "ERROR!: Could not open file for reading\n    $fonts,\n   - quitting\n";

    while ( $entry = <FILEIN> ) {
        chomp($entry);
        $font_map{$entry} = 1;
        }
    close(FILEIN);
    }

if ($got_table_file) {
    open(FILEIN, "<$tables")  || die "ERROR!: Could not open file for reading\n    $tables,\n   - quitting\n";

    while ( $entry = <FILEIN> ) {
        chomp($entry);
        $table_map{$entry} = 1;
        }
    close(FILEIN);
    }

if ($got_xref_file) {
    open(FILEIN, "<$xrefs")  || die "ERROR!: Could not open file for reading\n    $xrefs,\n   - quitting\n";

    while ( $entry = <FILEIN> ) {
        chomp($entry);
        $xref_map{$entry} = 1;
        }
    close(FILEIN);
    }

if ($got_color_file) {
    open(FILEIN, "<$colors")  || die "ERROR!: Could not open file for reading\n    $colors,\n   - quitting\n";

    while ( $entry = <FILEIN> ) {
        chomp($entry);
        $color_map{$entry} = 1;
        }
    close(FILEIN);
    }

if (!($got_tag_file) && !($got_color_file) && !($got_font_file) && !($got_table_file) && !($got_xref_file)) {
    $error_msg = "Error! Neither Color, Font, Table, Xref, nor Paragraph Tag File specified";
    &Bailout;
    }

if ($got_file) {
    open(FILEIN, "<$in_filename")  || die "ERROR!: Could not open file for reading\n    $filename,\n   - quitting\n";
    }
else {
    $error_msg = "Error! File not specified";
    &Bailout;
    }

# First go through the catalog, and find non-standard tags that are
# defined there.
#
# Then go through the whole file, looking for uses of these 
# and other non-standard tags.
# 
#

my $prefix = "\nFile $in_filename :";
my %tag_catalog;
my %font_catalog;
my %color_catalog;
my %table_catalog;
my %xref_catalog;

&Find_catalog_rogues;

# Go back to the beginning and look for uses of the rogue tags
# that were not in the catalog
my %uncat_tag;
my %uncat_font;
my %uncat_color;
my %uncat_table;
my %uncat_xref;

&Find_rogue_tags;

# If "remove" is requested, deleted unused rogue catalog items

my @remove_tags;
my @remove_colors;
my @remove_fonts;
my @remove_tables;
my @remove_xrefs;
if ($remove) {
    &Remove_unused_catalog_rogues;
    }

close(FILEIN);

# Done, now print the results
my $error_count = 0;
my $count = 0;

if ($got_tag_file) {

    if (($remove) && (@remove_tags)) {
        print STDOUT "$prefix Rogue paragraph tags @remove_tags were removed from the paragraph catalog \n";
        }
    if (keys (%tag_catalog)) {
        print STDOUT "$prefix The following rogue paragraph tags were in the catalog \n";
        foreach $tag (keys (%tag_catalog) ) {
            $count = $tag_catalog{$tag} ;
            print STDOUT "    $tag $count \n";
            $error_count++;
            }
        }
    else {
        if (! (@remove_tags)) {
            print STDOUT "$prefix No rogue paragraph tags were defined in the catalog \n";
            }
        }

    if (keys (%uncat_tag)) {
        print STDOUT "$prefix The following rogue paragraph tags were used but not in the catalog \n";
        foreach $tag (keys (%uncat_tag) ) {
            print STDOUT "    $tag $uncat_tag{$tag} \n";
            $error_count++;
            }
        }
    else {
        print STDOUT "$prefix No uncatalogged rogue paragraph tags were used in the file \n";
        }
    }

if ($got_font_file) {
    if (($remove) && (@remove_fonts)) {
        print STDOUT "$prefix Rogue fonts @remove_fonts were removed from the font catalog \n";
        }
    if (keys (%font_catalog)) {
        print STDOUT "$prefix The following rogue fonts were in the catalog \n";
        foreach $font (keys (%font_catalog) ) {
            $count = $font_catalog{$font} ;
            print STDOUT "    $font $count \n";
            $error_count++;
            }
        }
    else {
        if (! (@remove_fonts)) {
            print STDOUT "$prefix No rogue fonts were defined in the catalog \n";
            }
        }

    if (keys (%uncat_font)) {
        print STDOUT "$prefix The following rogue fonts were used but not in the catalog \n";
        foreach $font (keys (%uncat_font) ) {
            print STDOUT "    $font $uncat_font{$font} \n";
            $error_count++;
            }
        }
    else {
        print STDOUT "$prefix No uncatalogged rogue fonts were used in the file \n";
        }
    }


if ($got_color_file) {
    if (($remove) && (@remove_colors)) {
        print STDOUT "$prefix Rogue colors @remove_colors were removed from the color catalog \n";
        }
    if (keys (%color_catalog)) {
        print STDOUT "$prefix The following rogue colors were in the catalog \n";
        foreach $color (keys (%color_catalog) ) {
            $count = $color_catalog{$color} ;
            print STDOUT "    $color $count \n";
            $error_count++;
            }
        }
    else {
        if (! (@remove_colors)) {
            print STDOUT "$prefix No rogue colors were defined in the catalog \n";
            }
        }

    if (keys (%uncat_color)) {
        print STDOUT "$prefix The following rogue colors were used but not in the catalog \n";
        foreach $color (keys (%uncat_color) ) {
            print STDOUT "    $color $uncat_color{$color} \n";
            $error_count++;
            }
        }
    else {
        print STDOUT "$prefix No uncatalogged rogue colors were used in the file \n";
        }
    }

if ($got_table_file) {
    if (($remove) && (@remove_tables)) {
        print STDOUT "$prefix Rogue tables @remove_tables were removed from the table catalog \n";
        }
    if (keys (%table_catalog)) {
        print STDOUT "$prefix The following rogue tables were in the catalog \n";
        foreach $table (keys (%table_catalog) ) {
            $count = $table_catalog{$table} ;
            print STDOUT "    $table $count \n";
            $error_count++;
            }
        }
    else {
        if (! (@remove_tables)) {
            print STDOUT "$prefix No rogue tables were defined in the catalog \n";
            }
        }

    if (keys (%uncat_table)) {
        print STDOUT "$prefix The following rogue tables were used but not in the catalog \n";
        foreach $table (keys (%uncat_table) ) {
            print STDOUT "    $table $uncat_table{$table} \n";
            $error_count++;
            }
        }
    else {
        print STDOUT "$prefix No uncatalogged rogue tables were used in the file \n";
        }
    }

if ($got_xref_file) {
    if (($remove) && (@remove_xrefs)) {
        print STDOUT "$prefix Rogue xrefs @remove_xrefs were removed from the xref catalog \n";
        }
    if (keys (%xref_catalog)) {
        print STDOUT "$prefix The following rogue xrefs were in the catalog \n";
        foreach $xref (keys (%xref_catalog) ) {
            $count = $xref_catalog{$xref} ;
            print STDOUT "    $xref $count \n";
            $error_count++;
            }
        }
    else {
        if (! (@remove_xrefs)) {
            print STDOUT "$prefix No rogue xrefs were defined in the catalog \n";
            }
        }

    if (keys (%uncat_xref)) {
        print STDOUT "$prefix The following rogue xrefs were used but not in the catalog \n";
        foreach $xref (keys (%uncat_xref) ) {
            print STDOUT "    $xref $uncat_xref{$xref} \n";
            $error_count++;
            }
        }
    else {
        print STDOUT "$prefix No uncatalogged rogue xrefs were used in the file \n";
        }
    }

exit $error_count;
########################################################################

sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
}

sub Find_rogue_tags {
# Go through the file from the beginning, looking for the use of tags
# not in the legal lists
my $substring;

undef %uncat_tag;
undef %uncat_table;
undef %uncat_font;
undef %uncat_color;
undef %uncat_xref;
seek (FILEIN, 0 , 0);

    while ( $entry = <FILEIN> ) {
        if (($got_tag_file) && 
           (( $entry =~ /^\s*<PgfTag/ ) || ( $entry =~ /^\s*<PgfNextTag/ ))) {
            # found the beginning of a paragraph tag
            $this_tag = substr($entry, index($entry, "`")+1, -3);
            ($verbose) && print STDOUT "found paragraph tag name $this_tag \n";

            if (($this_tag) && (exists ($tag_catalog{$this_tag}) )) {
                # found a match to a defined rogue tag
                $tag_catalog{$this_tag}++ ;
                ($verbose) && print STDOUT "incremented rogue $this_tag count \n";
                }
            elsif (($this_tag) && (! $tag_map{$this_tag} )) {
                # found a match to an uncatalogged rogue tag
                $uncat_tag{$this_tag}++ ;
                ($verbose) && print STDOUT "incremented uncatalogged $this_tag count \n";
                }
            }
        elsif (($got_tag_file) && ( $entry =~ /^\s*<XRefDef .*\[.*\]/ )) {
            # found paragraph tag(s) used in xref definition
            ($verbose) && print STDOUT "found xref def with paragraph tags $entry \n";
            $substring = substr($entry, index($entry, "[")+1, ( index($entry, "]") - index($entry, "[") -1 ));
            ($verbose) && print STDOUT "    xref def substring $substring \n";
            @xref_tag_list = split(",", $substring);
            foreach $this_tag (@xref_tag_list) {
                ($verbose) && print STDOUT "found xref paragraph tag name $this_tag \n";
                if ( exists ($tag_catalog{$this_tag} )) {
                    # found a match to a defined rogue tag
                    $tag_catalog{$this_tag}++ ;
                    ($verbose) && print STDOUT "incremented tag rogue $this_tag count \n";
                    }
                elsif (! $tag_map{$this_tag} ) {
                    # found a match to an uncatalogged rogue tag
                    $uncat_tag{$this_tag}++ ;
                    ($verbose) && print STDOUT "incremented uncatalogged tag $this_tag count \n";
                    }
                }
            }

        if (($got_font_file) && 
              (( $entry =~ /^\s*<FTag/ ) || 
              (( $entry =~ /^\s*<XRefDef `</ ) && (! $entry =~ /^\s*<XRefDef `<\$/ )))) {

            if ( $entry =~ /^\s*<FTag/ ) {
                # found the beginning of a font tag
                $this_tag = substr($entry, index($entry, "`")+1, -3);
                ($verbose) && print STDOUT "found font tag name $this_tag \n";
            }
            elsif (( $entry =~ /^\s*<XRefDef `</ ) && (! $entry =~ /^\s*<XRefDef `<\$/ )) {
                # found the beginning of a font reference
                $char_offset = index($entry, "`")+2;
                $this_tag = substr($entry, $char_offset, index($entry, "\>") - $char_offset-1);
                ($verbose) && print STDOUT "found font xref tag name $this_tag \n";
            }

            if (($this_tag) && (exists ($font_catalog{$this_tag}) )) {
                # found a match to a rogue tag
                $font_catalog{$this_tag}++ ;
                ($verbose) && print STDOUT "incremented font rogue $this_tag count \n";
                }
            elsif (($this_tag) && (! $font_map{$this_tag} )) {
                # found a match to an uncatalogged rogue tag
                $uncat_font{$this_tag}++ ;
                ($verbose) && print STDOUT "incremented font uncatalogged $this_tag count \n";
                }
            }

        if (($got_color_file) && 
              (( $entry =~ /^\s*<ColorTag/ ) || ( $entry =~ /^\s*<[a-zA-Z]*Color `/ ))) {
            # found the beginning of a color tag or color reference
            $this_tag = substr($entry, index($entry, "`")+1, -3);
            ($verbose) && print STDOUT "found color tag name $this_tag \n";

            if (($this_tag) && (exists ($color_catalog{$this_tag}) )) {
                # found a match to a rogue tag
                $color_catalog{$this_tag}++ ;
                ($verbose) && print STDOUT "incremented color rogue $this_tag count \n";
                }
            elsif (($this_tag) && (! $color_map{$this_tag} )) {
                # found a match to an uncatalogged rogue tag
                $uncat_color{$this_tag}++ ;
                ($verbose) && print STDOUT "incremented uncatalogged color $this_tag count \n";
                }
            }

        if (($got_table_file) && ( $entry =~ /^\s*<TblTag/ )) {
            # found the beginning of a table tag or table reference
            $this_tag = substr($entry, index($entry, "`")+1, -3);
            ($verbose) && print STDOUT "found table tag name $this_tag \n";

            if (($this_tag) && (exists ($table_catalog{$this_tag}) )) {
                # found a match to a rogue tag
                $table_catalog{$this_tag}++ ;
                ($verbose) && print STDOUT "incremented table rogue $this_tag count \n";
                }
            elsif (($this_tag) && (! $table_map{$this_tag} )) {
                # found a match to an uncatalogged rogue tag
                $uncat_table{$this_tag}++ ;
                ($verbose) && print STDOUT "incremented uncatalogged table $this_tag count \n";
                }
            }

        if (($got_xref_file) && ( $entry =~ /^\s*<XRefName / )) {
            # found the beginning of a xref tag or xref reference
            $this_tag = substr($entry, index($entry, "`")+1, -3);
            ($verbose) && print STDOUT "found xref tag name $this_tag \n";

            if (($this_tag) && (exists ($xref_catalog{$this_tag}) )) {
                # found a match to a rogue tag
                $xref_catalog{$this_tag}++ ;
                ($verbose) && print STDOUT "incremented xref rogue $this_tag count \n";
                }
            elsif (($this_tag) && (! $xref_map{$this_tag} )) {
                # found a match to an uncatalogged rogue tag
                $uncat_xref{$this_tag}++ ;
                ($verbose) && print STDOUT "incremented uncatalogged xref $this_tag count \n";
                }
            }

        }
    }

sub Remove_unused_catalog_rogues () {
    # First figure out whether there is anything to remove
    my $remove_count = 0;

    my $found_pgf_catalog = 0;
    my $done_pgf_catalog = 0;
    my $found_color_catalog = 0;
    my $done_color_catalog = 0;
    my $found_font_catalog = 0;
    my $done_font_catalog = 0;
    my $found_table_catalog = 0;
    my $done_table_catalog = 0;
    my $found_xref_catalog = 0;
    my $done_xref_catalog = 0;
    my $prior_line;
    my $ok_to_print = 1;
    
    if ($got_tag_file) {
        if (keys (%tag_catalog)) {
            foreach $tag (keys (%tag_catalog) ) {
                if ( $tag_catalog{$tag} == 1 ) {
                    push (@remove_tags, $tag );
                    $remove_count++;
                    }
                }
            }
            ($verbose) && print STDOUT "Got tags to remove @remove_tags \n";
        }
    
    if ($got_font_file) {
        if (keys (%font_catalog)) {
            foreach $tag (keys (%font_catalog) ) {
                if ( $font_catalog{$tag} == 1 ) {
                    push (@remove_fonts, $tag );
                    $remove_count++;
                    }
                }
            }
            ($verbose) && print STDOUT "Got fonts to remove @remove_fonts \n";
        }
    
     if ($got_color_file) {
        if (keys (%color_catalog)) {
            foreach $tag (keys (%color_catalog) ) {
                if ( $color_catalog{$tag} == 1 ) {
                    push (@remove_colors, $tag );
                    $remove_count++;
                    }
                }
            }
            ($verbose) && print STDOUT "Got colors to remove @remove_colors \n";
        }
    
     if ($got_table_file) {
        if (keys (%table_catalog)) {
            foreach $tag (keys (%table_catalog) ) {
                if ( $table_catalog{$tag} == 1 ) {
                    push (@remove_tables, $tag );
                    $remove_count++;
                    }
                }
            }
            ($verbose) && print STDOUT "Got tables to remove @remove_tables \n";
        }
    
     if ($got_xref_file) {
        if (keys (%xref_catalog)) {
            foreach $tag (keys (%xref_catalog) ) {
                if ( $xref_catalog{$tag} == 1 ) {
                    push (@remove_xrefs, $tag );
                    $remove_count++;
                    }
                }
            }
            ($verbose) && print STDOUT "Got xrefs to remove @remove_xrefs \n";
        }
    
   if ($remove_count) {
        open(FILEOUT, ">$in_filename.retagged")  || die "ERROR!: Could not open file for writing\n    $filename.retagged,\n   - quitting\n";
        select FILEOUT;

        seek (FILEIN, 0 , 0);

        while ( $entry = <FILEIN> ) {
            # copy input file content to output file, while looking for
            # paragraph and other tags

            if (($got_tag_file) && (! $done_pgf_catalog)) {   
                # figure out if we are within the paragraph catalog definition
                if ((! $found_pgf_catalog ) && ( $entry =~ /^\s*<PgfCatalog\s*$/ )) {
                    $found_pgf_catalog = 1;
                    ($verbose) && print STDOUT "found start of PgfCatalog \n";
                    }
                elsif ( $entry =~ /^\s*> # end of PgfCatalog\s*$/ ) {
                    $done_pgf_catalog = 1;
                    ($verbose) && print STDOUT "found end of PgfCatalog \n";
                    }

                # If we are in the paragraph catalog, and if the entry is to be
                # removed from the catalog, then we cause the catalog entry to not be printed
                if (( $found_pgf_catalog ) && (! $done_pgf_catalog ) && ( $entry =~ /^\s*<Pgf\s*$/ )) {
                    $prior_line = $entry; # this line has format decalaration
                    $entry = <FILEIN>;    # this line has tag name
                    if ( $entry =~ /^\s*<PgfTag/ ) {
                        # found the beginning of a paragraph tag
                        $this_tag = substr($entry, index($entry, "`")+1, -3);
                        ($verbose) && print STDOUT "found paragraph tag name $this_tag \n";
                        if ((exists $tag_catalog{$this_tag} ) && ( $tag_catalog{$this_tag} == 1 )){
                            # found a match to a paragraph to be uncatalogged
                            ($verbose) && print STDOUT "found paragraph tag $this_tag to delete \n";
                            $ok_to_print = 0; #prevent printing for one line
                            # eat the paragraph declaration
                            while ( $entry !~ /^\s*> # end of Pgf\s*$/ ) {
                                $entry = <FILEIN>;
                                ($verbose) && print STDOUT "    eating  $entry";
                                }

                            delete $tag_catalog{$this_tag};
                            ($verbose) && print STDOUT "Deleted paragraph definition $this_tag \n";
                            }
                        else {
                            # no match, print to account for the look-ahead
                            print FILEOUT "$prior_line";
                            }
                        }
                    else {
                        ($verbose) && print STDOUT "found unexpected lack of tag name declaration \n";
                        print FILEOUT "$prior_line";
                        }
                    }
                }

            if (($got_color_file) && (! $done_color_catalog)) {   
                # figure out if we are within the color catalog definition
                if ((! $found_color_catalog ) && ( $entry =~ /^\s*<ColorCatalog\s*$/ )) {
                    $found_color_catalog = 1;
                    ($verbose) && print STDOUT "found start of ColorCatalog \n";
                    }
                elsif ( $entry =~ /^\s*> # end of ColorCatalog\s*$/ ) {
                    $done_color_catalog = 1;
                    ($verbose) && print STDOUT "found end of ColorCatalog \n";
                    }

                # If we are in the color catalog, and if the entry is to be
                # removed from the catalog, then we cause the catalog entry to not be printed
                if (( $found_color_catalog ) && (! $done_color_catalog ) && ( $entry =~ /^\s*<Color\s*$/ )) {
                    $prior_line = $entry; # this line has format decalaration
                    $entry = <FILEIN>;    # this line has tag name
                    if ( $entry =~ /^\s*<ColorTag/ ) {
                        # found the beginning of a color tag
                        $this_tag = substr($entry, index($entry, "`")+1, -3);
                        ($verbose) && print STDOUT "found color tag name $this_tag \n";
                        if ((exists $color_catalog{$this_tag} ) && ( $color_catalog{$this_tag} == 1 )){
                            # found a match to a color to be uncatalogged
                            ($verbose) && print STDOUT "found color tag $this_tag to delete \n";
                            $ok_to_print = 0; #prevent printing for one line
                            # eat the color declaration
                            while ( $entry !~ /^\s*> # end of Color\s*$/ ) {
                                $entry = <FILEIN>;
                                ($verbose) && print STDOUT "    eating  $entry";
                                }

                            delete $color_catalog{$this_tag};
                            ($verbose) && print STDOUT "Deleted color definition $this_tag \n";
                            }
                        else {
                            # no match, print to account for the look-ahead
                            print FILEOUT "$prior_line";
                            }
                        }
                    else {
                        ($verbose) && print STDOUT "found unexpected lack of tag name declaration \n";
                        print FILEOUT "$prior_line";
                        }
                    }
                }

            if (($got_table_file) && (! $done_table_catalog)) {   
                # figure out if we are within the table catalog definition
                if ((! $found_table_catalog ) && ( $entry =~ /^\s*<TblCatalog\s*$/ )) {
                    $found_table_catalog = 1;
                    ($verbose) && print STDOUT "found start of TblCatalog \n";
                    }
                elsif ( $entry =~ /^\s*> # end of TblCatalog\s*$/ ) {
                    $done_table_catalog = 1;
                    ($verbose) && print STDOUT "found end of TblCatalog \n";
                    }

                # If we are in the table catalog, and if the entry is to be
                # removed from the catalog, then we cause the catalog entry to not be printed
                if (( $found_table_catalog ) && (! $done_table_catalog ) && ( $entry =~ /^\s*<TblFormat\s*$/ )) {
                    $prior_line = $entry; # this line has format decalaration
                    $entry = <FILEIN>;    # this line has tag name
                    if ( $entry =~ /^\s*<TblTag/ ) {
                        # found the beginning of a table tag
                        $this_tag = substr($entry, index($entry, "`")+1, -3);
                        ($verbose) && print STDOUT "found table tag name $this_tag \n";
                        if ((exists $table_catalog{$this_tag} ) && ( $table_catalog{$this_tag} == 1 )){
                            # found a match to a table to be uncatalogged
                            ($verbose) && print STDOUT "found table tag $this_tag to delete \n";
                            $ok_to_print = 0; #prevent printing for one line
                            # eat the table declaration
                            while ( $entry !~ /^\s*> # end of TblFormat\s*$/ ) {
                                $entry = <FILEIN>;
                                ($verbose) && print STDOUT "    eating  $entry";
                                }

                            delete $table_catalog{$this_tag};
                            ($verbose) && print STDOUT "Deleted table definition $this_tag \n";
                            }
                        else {
                            # no match, print to account for the look-ahead
                            print FILEOUT "$prior_line";
                            }
                        }
                    else {
                        ($verbose) && print STDOUT "found unexpected lack of tag name declaration \n";
                        print FILEOUT "$prior_line";
                        }
                    }
                }

            if (($got_xref_file) && (! $done_xref_catalog)) {   
                # figure out if we are within the xref catalog definition
                if ((! $found_xref_catalog ) && ( $entry =~ /^\s*<XRefFormats\s*$/ )) {
                    $found_xref_catalog = 1;
                    ($verbose) && print STDOUT "found start of XRefFormats \n";
                    }
                elsif ( $entry =~ /^\s*> # end of XRefFormats\s*$/ ) {
                    $done_xref_catalog = 1;
                    ($verbose) && print STDOUT "found end of XRefFormats \n";
                    }

                # If we are in the xref catalog, and if the entry is to be
                # removed from the catalog, then we cause the catalog entry to not be printed
                if (( $found_xref_catalog ) && (! $done_xref_catalog ) && ( $entry =~ /^\s*<XRefFormat\s*$/ )) {
                    $prior_line = $entry; # this line has format decalaration
                    $entry = <FILEIN>;    # this line has tag name
                    if ( $entry =~ /^\s*<XRefName `/ ) {
                        # found the beginning of an xref tag
                        $this_tag = substr($entry, index($entry, "`")+1, -3);
                        ($verbose) && print STDOUT "found xref tag name $this_tag \n";
                        if ((exists $xref_catalog{$this_tag} ) && ( $xref_catalog{$this_tag} == 1 )){
                            # found a match to a xref to be uncatalogged
                            ($verbose) && print STDOUT "found xref tag $this_tag to delete \n";
                            $ok_to_print = 0; #prevent printing for one line
                            # eat the xref declaration
                            while ( $entry !~ /^\s*> # end of XRefFormat\s*$/ ) {
                                $entry = <FILEIN>;
                                ($verbose) && print STDOUT "    eating  $entry";
                                }

                            delete $xref_catalog{$this_tag};
                            ($verbose) && print STDOUT "Deleted xref definition $this_tag \n";
                            }
                        else {
                            # no match, print to account for the look-ahead
                            print FILEOUT "$prior_line";
                            }
                        }
                    else {
                        ($verbose) && print STDOUT "found unexpected lack of tag name declaration \n";
                        print FILEOUT "$prior_line";
                        }
                    }
                }

            if (($got_font_file) && (! $done_font_catalog)) {
                # figure out if we are within the font catalog definition
                if ((! $found_font_catalog ) && ( $entry =~ /^\s*<FontCatalog\s*$/ )) {
                    $found_font_catalog = 1;
                    ($verbose) && print STDOUT "found start of FontCatalog \n";
                    }
                elsif ( $entry =~ /^\s*> # end of FontCatalog\s*$/ ) {
                    $done_font_catalog = 1;
                    ($verbose) && print STDOUT "found end of FontCatalog \n";
                    }

                # If we are in the font catalog, and if the entry is to be
                # removed from the catalog, then we cause the catalog entry to not be printed
                if (( $found_font_catalog ) && (! $done_font_catalog ) && ( $entry =~ /^\s*<Font\s*$/ )) {
                    $prior_line = $entry; # this line has format decalaration
                    $entry = <FILEIN>;    # this line has tag name
                    if ( $entry =~ /^\s*<FTag/ ) {
                        # found the beginning of a font tag
                        $this_tag = substr($entry, index($entry, "`")+1, -3);
                        ($verbose) && print STDOUT "found font tag name $this_tag \n";
                        if ((exists $font_catalog{$this_tag} ) && ( $font_catalog{$this_tag} == 1 )){
                            # found a match to a font to be uncatalogged
                            ($verbose) && print STDOUT "found font tag $this_tag to delete \n";
                            $ok_to_print = 0; #prevent printing for one line
                            # eat the font declaration
                            while ( $entry !~ /^\s*> # end of Font\s*$/ ) {
                                $entry = <FILEIN>;
                                ($verbose) && print STDOUT "    eating  $entry";
                                }

                            delete $font_catalog{$this_tag};
                            ($verbose) && print STDOUT "Deleted font definition $this_tag \n";
                            }
                        else {
                            # no match, print to account for the look-ahead
                            print FILEOUT "$prior_line";
                            }
                        }
                    else {
                        ($verbose) && print STDOUT "found unexpected lack of tag name declaration \n";
                        print FILEOUT "$prior_line";
                        }
                    }
                }

            ( $ok_to_print ) && print FILEOUT "$entry";
            $ok_to_print = 1;
        }
        close(FILEOUT);
        close(FILEIN);
        
        # Since removing the rogue catalog items may also have deleted
        # some rogue uses, re-check the rogue counts in the new file:
        open(FILEIN, "<$in_filename.retagged")  || die "ERROR!: Could not open file for reading\n    $in_filename.retagged,\n   - quitting\n";
        &Find_catalog_rogues;
        &Find_rogue_tags;

        }
    }


sub Find_catalog_rogues () {

    my $char_offset;
    my $found_pgf_catalog = 0;
    my $done_pgf_catalog = 0;
    my $found_font_catalog = 0;
    my $done_font_catalog = 0;
    my $found_table_catalog = 0;
    my $done_table_catalog = 0;
    my $found_xref_catalog = 0;
    my $done_xref_catalog = 0;
    my $found_color_catalog = 0;
    my $done_color_catalog = 0;
    my $prior_line;
    my $ok_to_print = 1;
    my @xref_tag_list;
    my $prior_tag;


    undef %tag_catalog;
    undef %font_catalog;
    undef %table_catalog;
    undef %xref_catalog;
    undef %color_catalog;
    seek (FILEIN, 0 , 0);

    while ( $entry = <FILEIN> )  {

        if ( $entry !~ /^\s*<TextFlow\s*$/ ) {
            # Search through MIF catalog section, while looking for
            # paragraph and other tag definitions

            if ($got_tag_file)  {   
                # figure out if we are within the paragraph catalog definition
                if ((! $found_pgf_catalog ) && ( $entry =~ /^\s*<PgfCatalog\s*$/ )) {
                    $found_pgf_catalog = 1;
                    ($verbose) && print STDOUT "found start of PgfCatalog \n";
                    }
                elsif ((! $done_pgf_catalog ) && ( $entry =~ /^\s*> # end of PgfCatalog\s*$/ )) {
                    $done_pgf_catalog = 1;
                    ($verbose) && print STDOUT "found end of PgfCatalog \n";
                    }

                # If we are in the paragraph catalog, collect any non-standard
                # tag definitions
                if (( $found_pgf_catalog ) && (! $done_pgf_catalog ) && ( $entry =~ /^\s*<Pgf\s*$/ )) {
                    $prior_line = $entry;
                    $entry = <FILEIN>;
                    if ( $entry =~ /^\s*<PgfTag/ ) {
                        # found the beginning of a paragraph tag
                        $this_tag = substr($entry, index($entry, "`")+1, -3);
                        ($verbose) && print STDOUT "found paragraph tag definition $this_tag \n";
                        if (! $tag_map{$this_tag} ) {
                            # found a rogue paragraph tag
                            $tag_catalog{$this_tag} = 0;
                            ($verbose) && print STDOUT "found rogue paragraph definition $this_tag \n";
                            # Now look to see if it defines itself as the PgfNextTag
                            $entry = <FILEIN>; # tag use
                            $entry = <FILEIN>;
                            $prior_tag = $this_tag;
                            $this_tag = substr($entry, index($entry, "`")+1, -3);
                            ($verbose) && print STDOUT "found paragraph next tag definition $this_tag \n";
                            if ($prior_tag eq $this_tag) {
                                $tag_catalog{$this_tag}--; #decrement it so that when counted later it will not appear as a use of the tag
                                ($verbose) && print STDOUT "    decremented paragraph $this_tag \n";
                                }
                            }
                        }
                    }
                }

            if ($got_font_file)  {
                # figure out if we are within the font catalog definition
                if ((! $found_font_catalog ) && ( $entry =~ /^\s*<FontCatalog\s*$/ )) {
                    $found_font_catalog = 1;
                    ($verbose) && print STDOUT "found start of font Catalog \n";
                    }
                elsif ((! $done_font_catalog ) && ( $entry =~ /^\s*> # end of FontCatalog\s*$/ )) {
                    $done_font_catalog = 1;
                    ($verbose) && print STDOUT "found end of font Catalog \n";
                    }

                # If we are in the font catalog, collect any non-standard
                # font tag definitions
                if (( $found_font_catalog ) && (! $done_font_catalog ) && ( $entry =~ /^\s*<Font\s*$/ )) {
                    $prior_line = $entry;
                    $entry = <FILEIN>;
                    if ( $entry =~ /^\s*<FTag/ ) {
                        # found the beginning of a font tag
                        $this_tag = substr($entry, index($entry, "`")+1, -3);
                        ($verbose) && print STDOUT "found font tag definition $this_tag \n";
                        if (! $font_map{$this_tag} ) {
                            # found a rogue font tag
                            $font_catalog{$this_tag} = 0;
                            ($verbose) && print STDOUT "found rogue font definition $this_tag \n";
                            }
                        }
                    }
                }

            if ($got_color_file)  {
                # figure out if we are within the color catalog definition
                if ((! $found_color_catalog ) && ( $entry =~ /^\s*<ColorCatalog\s*$/ )) {
                    $found_color_catalog = 1;
                    ($verbose) && print STDOUT "found start of color Catalog \n";
                    }
                elsif ((! $done_color_catalog ) && ( $entry =~ /^\s*> # end of ColorCatalog\s*$/ )) {
                    $done_color_catalog = 1;
                    ($verbose) && print STDOUT "found end of color Catalog \n";
                    }

                # If we are in the color catalog, collect any non-standard
                # color tag definitions
                if (( $found_color_catalog ) && (! $done_color_catalog ) && ( $entry =~ /^\s*<Color\s*$/ )) {
                    $prior_line = $entry;
                    $entry = <FILEIN>;
                    if ( $entry =~ /^\s*<ColorTag/ ) {
                        # found the beginning of a color tag
                        $this_tag = substr($entry, index($entry, "`")+1, -3);
                        ($verbose) && print STDOUT "found color tag definition $this_tag \n";
                        if (! $color_map{$this_tag} ) {
                            # found a rogue color tag
                            $color_catalog{$this_tag} = 0;
                            ($verbose) && print STDOUT "found rogue color definition $this_tag \n";
                            }
                        }
                    }
                }
                
            if ($got_table_file)  {
                # figure out if we are within the table catalog definition
                if ((! $found_table_catalog ) && ( $entry =~ /^\s*<TblCatalog\s*$/ )) {
                    $found_table_catalog = 1;
                    ($verbose) && print STDOUT "found start of table Catalog \n";
                    }
                elsif ((! $done_table_catalog ) && ( $entry =~ /^\s*> # end of TblCatalog\s*$/ )) {
                    $done_table_catalog = 1;
                    ($verbose) && print STDOUT "found end of table Catalog \n";
                    }

                # If we are in the table catalog, collect any non-standard
                # table tag definitions
                if (( $found_table_catalog ) && (! $done_table_catalog ) && ( $entry =~ /^\s*<TblFormat\s*$/ )) {
                    $prior_line = $entry;
                    $entry = <FILEIN>;
                    if ( $entry =~ /^\s*<TblTag/ ) {
                        # found the beginning of a table tag
                        $this_tag = substr($entry, index($entry, "`")+1, -3);
                        ($verbose) && print STDOUT "found table tag definition $this_tag \n";
                        if (! $table_map{$this_tag} ) {
                            # found a rogue table tag
                            $table_catalog{$this_tag} = 0;
                            ($verbose) && print STDOUT "found rogue table definition $this_tag \n";
                            }
                        }
                    }
                }
                
            if ($got_xref_file)  {
                # figure out if we are within the xref catalog definition
                if ((! $found_xref_catalog ) && ( $entry =~ /^\s*<XRefFormats\s*$/ )) {
                    $found_xref_catalog = 1;
                    ($verbose) && print STDOUT "found start of XRefFormats \n";
                    }
                elsif ((! $done_xref_catalog ) && ( $entry =~ /^\s*> # end of XRefFormats\s*$/ )) {
                    $done_xref_catalog = 1;
                    ($verbose) && print STDOUT "found end of XRefFormats \n";
                    }

                # If we are in the xref catalog, collect any non-standard
                # xref tag definitions
                if (( $found_xref_catalog ) && (! $done_xref_catalog ) && ( $entry =~ /^\s*<XRefFormat\s*$/ )) {
                    $prior_line = $entry;
                    $entry = <FILEIN>;
                    if ( $entry =~ /^\s*<XRefName / ) {
                        # found the beginning of a xref tag
                        $this_tag = substr($entry, index($entry, "`")+1, -3);
                        ($verbose) && print STDOUT "found xref tag definition $this_tag \n";
                        if (! $xref_map{$this_tag} ) {
                            # found a rogue xref tag
                            $xref_catalog{$this_tag} = 0;
                            ($verbose) && print STDOUT "found rogue xref definition $this_tag \n";
                            }
                        }
                    }
                }
                
            }
            else {
                ($verbose) && print STDOUT "found end of catalog section \n";
                last;
                }
        }
    }
