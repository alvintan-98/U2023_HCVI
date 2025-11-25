#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] -f[ile] <file name> [ -v[erbose] ]

 This specialized script is intended to further clean up and further
 refine Doxygen content that is output from the single-pass Doxy_parse
 script.
 
 The output file is the input_file.retagged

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
my $module_name = "";
my $module_unknown = 1;
my $str_index = 0;
my $dot_index = 0;
my $in_block = 0;
my $in_desc_block = 0;
my $in_code_block = 0;
my $in_see_also_block = 0;
my $in_synopsis_block = 0;
my $in_table = 0;
my @words;
my $indent = "";
my $entry = "";
my $prior_line = "";
my $ok_to_shorten = 1;

my $FILEIN;
my $FILEOUT;
my $prefix = "\nFile $in_filename :";


&File_open;

while ( $entry = <FILEIN> ) {
    # copy input file content to output file, while looking for
    # the stuff to omit or change
    
    &Delete_empty_lines;
    &On_every_line;

    &Synopsis;
    &Table;
    &Description;
    &Errors;
    &See_Also;
    &Example_Code;
    &Restrictions;
    &Context;

    &Print_prior_line_to_file;
    $prior_line = $entry;

    }
    
&Print_prior_line_to_file;


close(FILEIN);
close(FILEOUT);

exit 0;
########################################################################

sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
    }

sub On_every_line {

    if (($entry) && ($entry !~ /^\s*$/)){
        # remove empty italics:
        $entry =~ s|<i>\s*</i>||;

        # if line begins with "- ", remove <cr> from
        # preceding line, so Doxygen does not make it a bullet
        if ( $entry =~ /^\s*- / ) {
            $prior_line =~ s/\n/ /;
            }
            
        # Change bullet from text to Doxygen bullet
        $entry =~ s|^\s*BULLET\s*|- |g;
        $entry =~ s|\s*BULLET\s*|\n$indent- |g;
        }
    }

sub Print_prior_line_to_file {
    if (( $ok_to_print ) && ($prior_line)) {
        $_ = $prior_line;
        if ( $ok_to_shorten ) {
            &Fix_line_length;
            }
        print FILEOUT "$indent$_";
        }
    $ok_to_print = 1;
    }

sub Fix_line_length {
# Fixes long line lengths to fall between nom_line_length and
# max_line_length, by adding carriage returns as needed.
local $nom_line_length = 60;
local $max_line_length = 120;
local $space_index = 0;
local $line_length = length($_) ;
local $remainder = $line_length;
local $indent_spaces = "                                 ";
local $indent_str = "";

    if ($line_length > $max_line_length ) {
        if ( $_ =~ /^\s*\@cell{ / ) {
            $indent_str = substr($indent_spaces, 0, index($_, "\@cell{") + 7 + length($indent));
            }
        else {
            $indent_str = $indent;
            }
        while ( $remainder > $nom_line_length + ($max_line_length - $nom_line_length)/2 ) {
            $space_index = index( $_, " ", $nom_line_length + $space_index);
            if ( substr( $_, $space_index+1) =~ /^-/ ) { 
                #don't insert a Doxygen bullet, use another space
                $space_index = index( $_, " ", $space_index+2);
                }
            ( $verbose ) && print STDOUT "Got remainder length of $remainder, space_index $space_index\n";
            $remainder = length ( substr($_, $space_index+1));
            # install a new line and indent:
            $_ = substr($_, 0, $space_index) . "\n" . $indent_str . substr($_, $space_index+1);
            }
        }
    }


sub API_name_parentheses {
# Look for API names. If found, make sure it includes parentheses,
# and also remove module name if it matches this module.
local $index = 0;
local $end_index = 0;
local $api_name_end = "";
local $tmp_word = "";

    if ($_ =~ /[A-Z][A-Z]+\.[A-Z][a-zA-Z0-9]*/ ) {
        # entry includes an API name
        ($verbose) && print STDOUT "entry includes an API name $entry \n";
        @words = split(' ', $_);

        foreach $word (@words) {
            if (($word =~ /[A-Z][A-Z]+\.[A-Z][a-zA-Z0-9_]*/ ) &&
                (($word !~ /[A-Z][A-Z]+\.[A-Z][a-zA-Z0-9_]*\(/ ) ||
                (( $index < (@words -1)) && ( $words[$index+1] !~ /^\(/ ))) ) {
                # word has an API name but no parentheses
                if ( $word =~ /[a-zA-Z0-9_]+$/ ) {
                    # simple append case
                    $word = $word . "()";
                    ($verbose) && print STDOUT "Simple change API name to $word \n";
                    }
                else {
                    $dot_index = index($word, '.');
                    $api_name_end = substr( $word, $dot_index+1);
                    ($verbose) && print STDOUT "API_name_end is $api_name_end \n";
                    $api_name_end =~ s/[a-zA-Z0-9_]*//;
                    ($verbose) && print STDOUT "API_name_end is $api_name_end \n";
                    $api_name_end = substr($api_name_end, 0, 1); # 1st end char
                    ($verbose) && print STDOUT "API_name_end is $api_name_end \n";
                    $end_index = index($word, $api_name_end, $dot_index+1);
                    $tmp_word = substr( $word, 0, $end_index) . "()" . substr( $word, $end_index);
                    $word = $tmp_word;
                    }

                    ($verbose) && print STDOUT "Changed API name to $word $module_name \n";

                if ($word =~ /$module_name\.[A-Z][a-zA-Z0-9]*/ ) {
                    $word =~ s/$module_name\.//; # remove local module
                    ($verbose) && print STDOUT "Changed API name again to $word \n";
                    }

                $words[$index] = $word;
                }

            $index++;
            }

        $_ = join (' ', @words) . "\n";

        }
    }

sub Delete_empty_lines {
    # Delete consecutive empty lines:
    while ( ($entry) && ( $entry =~ /^\s*$/ ) && ( $prior_line =~ /^\s*$/ )){
        $entry = <FILEIN>;
        }
    }
sub Get_non_empty_line {
    while (($entry ) && ( $entry =~ /^\s*$/ )) {
        # Fetch lines until one has content
        $entry = <FILEIN>;
        &On_every_line;
        }
    }

sub File_open {
    if ($got_file) {
        open(FILEIN, "<$in_filename")  || die "$0 ERROR!: Could not open file for reading\n    $in_filename,\n   - quitting\n";

        open(FILEOUT, ">$in_filename.retagged")  || die "$0 ERROR!: Could not open file for writing\n    $in_filename.retagged,\n   - quitting\n";
        select FILEOUT;
        }
    else {
        $error_msg = "Error! File not specified";
        &Bailout;
        }
    }

sub Synopsis {
    # Synopsis should be the first block after the leading /**
    # Code here deletes prior line as required.
    # Also bullets synopsis entries, extracts module name if supplied.
    if (($entry) && ( $in_synopsis_block )) {

        &Get_non_empty_line; # prohibit empty lines within Synopsis entry list
        
        if ($entry =~ /^\s*\@/ ) {
            # in Synopsis until we reach @something
            $entry = "\n". $entry;
            $in_synopsis_block = 0;
            }
        else {
            # in Synopsis
            if (( $entry !~ /^\s*- / ) && ( $entry !~ /^\s*$/ )) {
                #bullet all synopsis entries
                $entry = "- " . $entry;
                }

            if ($entry =~ /[A-Z][A-Z]+\.[A-Z][a-zA-Z0-9]*/ ) {
                # entry includes an API name
                # get module name from syntax synopsis:
                $str_index = index($entry, " ");
                $dot_index = index($entry, '.');
                if (($str_index > 0 ) && ( $str_index < $dot_index )) {
                    $str_index = rindex($entry, " ", $dot_index);
                    $module_name = substr($entry, $str_index+1, $dot_index-$str_index-1);
                    }
                else {
                    $module_name = substr($entry, 0, $dot_index);
                    }
                ($verbose) && print STDOUT "$entry";
                ($verbose) && print STDOUT "str_index is $str_index, dot is $dot_index, module_name is $module_name\n";            
                $module_unknown = 0;
                }

            }
        }
    elsif (($entry) && ( $entry =~ /^\s*\@par\s+Synopsis\s*$/ )) {
        $in_synopsis_block = 1;
        $ok_to_shorten = 0;
        ($verbose) && print STDOUT "Found a Synopsis section in $entry";
        # Force new line after Synopsis par
        $entry = $entry . "\n";
        if ( $prior_line !~ /^\s*\/\*\*/) {
            $prior_line = $entry;     # over-write unwanted pre-synopsis line
            $ok_to_print = 0;
            }
        }
    }

sub Table {
    if (($entry) && ( $in_table )){
        $ok_to_shorten = 1; # allow long paras to print over multiple lines
        while (( $entry =~ /{/ ) && ( $entry !~ /}/ )) {
            $_ = <FILEIN>;
            chomp;
            chomp($entry );
            $entry = $entry . $_  . "\n";
            }
        
        if (( $entry =~ /^\s*\@endtable\s*$/ )) {
            ($verbose) && print STDOUT "Found an EndTable section in $entry";
            $in_table = 0;
            }

        if (( $entry =~ /^\s*\@cell\{\s*\}\s*$/ )) {
            $entry = "     \@emptycell\n";
            }

        if (( $entry =~ /^\s*\@cell\{/ )) {
            $_ = $entry;
            &API_name_parentheses ;
            if ( $_ ne $entry ) {
                $entry = "     " . $_;
                }
            }
        if (( $entry =~ /^\s*\@stackcell/ ) && ( $prior_line =~ /^\s*\@cell\{/ )) {
            # need to also "stack" the contents of the prior line
            $_ = $entry;
            my $stack_count = 0;
            my $stack_str = substr( $entry, 0, index( $entry, "{", 0));
            $stack_count = substr($stack_str, -1, 1);
            @words = split( " ", $prior_line );
            my $cell_count = $#words;
            ($verbose) && print STDOUT "Found stackcell $stack_count $stack_str $cell_count \n $prior_line $entry \n";
            if ( $cell_count == $stack_count + 1) {
                for( $index = 0; $index < $cell_count-1; $index++) {
                    if ( $index == 0 ) {
                        $words[$index] =~ s/\@cell/$stack_str/;
                        }
                    elsif ( $words[$index] !~ /\}/ ) {
                        $words[$index] = $words[$index] . ",";
                        }
                    }
                $prior_line = join (" ", @words) . "\n";
                ($verbose) && print STDOUT "Changed prior line to \n $prior_line \n";
                }
            else {
                print STDOUT "Unable to fix stackcells in line \n $prior_line";
                }
            }
        }
    elsif (($entry) && ( $entry =~ /^\s*\@starttable\s*$/ )) {
        ($verbose) && print STDOUT "Found a Table section in $entry";
        $in_table = 1;
        }
    }

sub Description {

    if (($entry) && ($in_desc_block)) {
        $ok_to_shorten = 1; # allow long paras to print over multiple lines
        if ($entry !~ /^\s*\@/ ) {
            # We are in the "Description" block until we get "@"
            $_ = $entry;
            &API_name_parentheses ;
            $entry = $_;

            if ( $entry =~ /^\s*Following is the description/ ) {
                if (index ($entry, '.') < 30 ) {
                    # sentence does not end on this line
                    ($verbose) && print STDOUT "Eating $entry";
                    $entry = <FILEIN>; # eat more unwanted text
                    }
                ($verbose) && print STDOUT "Eating $entry";
                $entry = <FILEIN>; # eat unwanted text
                &On_every_line;
                }
            }
         if ($entry =~ /^\s*\@/ ){
            # We are in the "Description" block until we get "@"
            $in_desc_block = 0;
            }
        }
    elsif ( ($entry) && ( $entry =~ /^\s*\@par Description\s*$/ )) {
        ($verbose) && print STDOUT "Found a Description section in $entry";
        # Force new line after Description par
        $entry = $entry . "\n";
        $in_desc_block = 1;
        }
    }

sub Context {
    # Context block is not printed at all if it only contains
    # "Not context dependent."
    local $location = 0;
    local $look_ahead = "";
    
    if ( ($entry) && ( $entry =~ /^\s*\@par Context\s*$/ )) {
        ($verbose) && print STDOUT "Found a Context section in $entry";
        $location = tell(FILEIN);
        $look_ahead = <FILEIN>;
        if ($look_ahead =~ /^\s*Not context dependent.\s*$/ ) {
            $entry = ""; # eat unwanted entry text, leave file pointer advanced
            }
        else {
            # context prints normally
            $ok_to_shorten = 1; # allow long paras to print over multiple lines
            seek(FILEIN,$location, 0);
            # Force new line after Context par
            $entry = $entry . "\n";
            }
        }
    }

sub Restrictions {
    # Restrictions block is not printed at all if it only contains
    # "No restrictions apply."
    local $location = 0;
    local $look_ahead = "";
    
    if ( ($entry) && ( $entry =~ /^\s*\@par Restrictions\s*$/ )) {
        ($verbose) && print STDOUT "Found a Restrictions section in $entry";
        $location = tell(FILEIN);
        $look_ahead = <FILEIN>;
        if ($look_ahead =~ /^\s*No restrictions apply.\s*$/ ) {
            $entry = ""; # eat unwanted entry text, leave file pointer advanced
            }
        else {
            # restrictions print normally
            $ok_to_shorten = 1; # allow long paras to print over multiple lines
            seek(FILEIN,$location, 0);
            # Force new line after Restrictions par
            $entry = $entry . "\n";
            }
        }
    }

sub Errors {
    # Errors block is not printed at all if it only contains
    # "No errors apply."
    local $location = 0;
    local $look_ahead = "";
    
    if ( ($entry) && ( $entry =~ /^\s*\@par Errors\s*$/ )) {
        ($verbose) && print STDOUT "Found an Errors section in $entry\n";
        $location = tell(FILEIN);
        $look_ahead = <FILEIN>;
        if ($look_ahead =~ /^\s*No errors apply.\s*$/ ) {
            $entry = ""; # eat unwanted entry text, leave file pointer advanced
            }
        else {
            # Errors print normally
            $ok_to_shorten = 1; # allow long paras to print over multiple lines
            seek(FILEIN,$location, 0);
            # Force new line after Errors par
            $entry = $entry . "\n";
            }
        }
    # All Error block entries get bulleted
    if (($entry) && ( $entry =~ /^\s*ERR_/ ) && ( $prior_line !~ /^\s*- / )) {
        # Bullet all error parameters
        $entry =~ s/ERR_/- ERR_/ ;
        }
    }

sub Example_Code {
    # Remove blank lines from within code examples. Remove the whole section if empty.
    local $location = 0;
    local $look_ahead = "";
    local $code_found = 0;
    local $example_code_found = 0;
    local $end_code_found = 0;
    local $max_while =  10;
    local $while_count = 0;
    
    if ( ($entry) && ( $entry =~ /^\s*\@par Examples\s*$/ )) {
        ($verbose) && print STDOUT "Found an Examples section in $entry\n";
        $location = tell(FILEIN);
        while (($while_count < $max_while) && ( ! $end_code_found )
              && ( ! $example_code_found )) { 
              $while_count++;
              $look_ahead = <FILEIN>;
              if ($code_found) {
                  if ($look_ahead =~ /\@endcode/ ) {
                    # found @endcode without any example code, skip the whole section
                    $end_code_found = 1;
                    $entry = ""; # eat unwanted entry text, leave file pointer advanced
                    }
                  elsif ($look_ahead !~ /^\s*$/ ) {
                    # example code found, print normally
                    $example_code_found = 1;
                    seek(FILEIN, $location, 0); # revert file pointer to original location
                    $ok_to_shorten = 0; # prevent long paras printing over multiple lines
                    }
                  }
               elsif ($look_ahead =~ /\@code/ ) {
                    $code_found = 1;
                    }
               } # end while
         # check for error
         if ($while_count >= $max_while) {
            # uh-oh, we didn't come out of the while loop cleanly.
            print STDOUT "Error in Example_Code while loop\n";
            seek(FILEIN, $location, 0); # revert file pointer to original location
            }
        }
               
                    
    if (($entry) && ($in_code_block) ) {
        if ( $entry =~ /\@endcode/ ) {
            $in_code_block = 0;
            }
        if ( $prior_line =~ /^\s*$/ ) {
            $ok_to_print = 0;
            }
        }
    elsif (($entry) && ( $entry =~ /\@code/ )) {
        $in_code_block = 1;
        }
    }

sub See_Also {
    # All See Also block entries get bulleted
    if (($entry) && ($in_see_also_block) ) {
        &Get_non_empty_line; # prohibit empty lines within See Also entry list
        $ok_to_shorten = 1; # allow long paras to print over multiple lines
        if (($entry !~ /^\s*\*\/\s*/ ) && ($entry !~ /^\s*\@par Synopsis\s*$/ )){
            $entry =~ s| +| |; # delete extra spaces
            if (( $entry !~ /^\s*$/) && ( $entry !~ /^\s*- / )) {
                # Bullet, if not bulleted already
                $entry = "- " . $entry;
                }
            $_ = $entry;
            &API_name_parentheses ;
            $entry = $_;
            }
        else {
            # We are in the "See Also" block until we get "*/"
            $in_see_also_block = 0;
            if ($entry =~ /^\s*\@par Synopsis\s*$/ ) {
                # we didn't get Doxygen comment begin or end
                $entry = "*/\n/**\n" . $entry;
                }
            }
        }
    elsif (($entry) && ( $entry =~ /^\s*\@par See [aA]lso\s*$/ )) {
        ($verbose) && print STDOUT "Found a See Also section in $entry";
        # Force new line after See Also par
        $entry = $entry . "\n";
        $in_see_also_block = 1;
        }
    }
