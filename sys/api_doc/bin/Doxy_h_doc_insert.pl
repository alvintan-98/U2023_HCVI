#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] -f[ile] <file name> -d[oc_file] <filename> [ -v[erbose] ]

 This specialized script is intended to automate certain steps of
 Doxygen content addition to a .h file. It takes cases of duplicate
 routine names and assigns them to use the same Doxygen help. It also
 tags enum and struct element comments for Doxygen use.

 The output file is the input_file.retagged

 -file    The MODULE.h file to have Doxygen content added. It is assumed
          that Doxy_h_prep.pl has already been run on this file.
 -docfile The source for Doxygen content. This file should be the output
          from Doxy_parse and then Doxy_parse_clean.pl
 -verbose Print a lot
 
"  
}

my $got_file=0;
my $got_doc_file=0;
my $verbose = 0;
my $in_filename;
my $doc_filename;

# parse the arguments
while (@ARGV){
    $arg = shift (@ARGV);
    
    if ($arg =~ /-f(ile)?/ ) {
        if (@ARGV) {
            $in_filename=shift (@ARGV);
            $got_file = 1;
            }
        else {
            $error_msg = "Error! .h File name argument missing";
            &Bailout;
            }            
        }
    
    elsif ($arg =~ /-d(oc_file)?/ ) {
        if (@ARGV) {
            $doc_filename=shift (@ARGV);
            $got_doc_file = 1;
            }
        else {
            $error_msg = "Error! Doc File name argument missing";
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
my $ok_to_print = 0;
my $flow_count = 0;
my $tag_count = 0;
my $module_name = "";
my $module_unknown = 1;
my $str_index = 0;
my $dot_index = 0;
my $index = 0;
my $in_block = 0;
my $in_enum_block = 0;
my @words;
my $spaces = "";
my $routine_name = "uninit routine name";
my $sought_routine = "uninit sought routine";
my $sought_signature = "uninit sought signature";
my $first_section = 0;
my %found_routines;
my %no_doc_routines;
my %doc_routines;
my %no_h_routines;
my $dupe = "_DUPLICATE";
my $api_signature = "";
my %doc_signatures;
my %doc_counts;
my %api_full_name;

my $FILEIN;
my $FILEOUT;


if ($got_file) {
    open(FILEIN, "<$in_filename")  || die "ERROR!: Could not open file for reading\n    $in_filename,\n   - quitting\n";

    open(FILEOUT, ">$in_filename.retagged")  || die "ERROR!: Could not open file for writing\n    $in_filename.retagged,\n   - quitting\n";
    select FILEOUT;
    }
else {
    $error_msg = "Error! .h File not specified";
    &Bailout;
    }

if ($got_doc_file) {
    open(DOCFILEIN, "<$doc_filename")  || die "ERROR!: Could not open file for reading\n    $doc_filename,\n   - quitting\n";
    while ( $entry = <DOCFILEIN> ) {
        if ( $entry =~ /^\s*\/\*\*\s*$/ ) {
            # found /**
            $first_section = $index;
            last;
            }
        $index = tell (DOCFILEIN); # file pointer before next read
        }
    ( $first_section == 0 ) && die "ERROR!: Could not find any '= section =' blocks in input doc file\n    $doc_filename,\n   - quitting\n";
    &GetAllDocAPI;  # find all the API names described in the doc file
    }
else {
    $error_msg = "Error! Doc File not specified";
    &Bailout;
    }

my $prefix = "\nFile $in_filename :";

while ( $entry = <FILEIN> ) {
    # copy input file content to output file, while looking for
    # the stuff to modify

    if (( $entry =~ /^\s*enum\s+/ ) || ( $entry =~ /^\s*struct\s+/ )) { 
        # starts an API enum or struct declaration
        ( $verbose ) && print STDOUT "Found enum $entry\n";
        $in_enum_block = 1;
        }
        
    if ( $in_enum_block ) {
        if ( $entry =~ /^\s*}/ ) {
            $in_enum_block = 0;
            }
        
        # change comments on enums or struct elements
        $entry =~ s|//|///<|;
        }

    if (( $entry =~ /^\s*public:\s+/ ) || ( $entry =~ /^\s*class\s+/ )){
        ( $verbose ) && print STDOUT "Found start of block $entry\n";
        $in_block = 1;
        }

    if ( $in_block ) {
        if (( $entry =~ /^\s*}/ ) || ( $entry =~ /^\s*private:\s*/ )) {
            ( $verbose ) && print STDOUT "Found end of block $entry\n";
            $in_block = 0;
            }
    
        if (( $entry =~ /\(/ ) && ( $entry !~ /^\s*\/\// )){
            # contains an API declaration

            $_ = $entry;
            &GetAPIname;
            ( $verbose ) && print STDOUT "API:$routine_name $api_signature\n";

            $spaces = substr($entry, 0, index($entry, $words[0], 0));
            if ( exists($doc_signatures{$api_signature} )) {
                # the specific signature was documented, use it as-is.
                ( $verbose ) && print STDOUT "Found doc match to signature $api_signature\n";
                $sought_signature = $api_signature;
                $sought_routine = $routine_name;
                &GetAPIdoc;
                }
            elsif ( exists($found_routines{$routine_name} )) {
                # the specific signature was not documented, but the API name was, and 
                # doc for it already exists in the .h file - use @copydoc.
                ( $verbose ) && print STDOUT "Using copydoc for $routine_name\n";
                print FILEOUT "\n";
                print FILEOUT $spaces."/** \@copydoc $routine_name() */\n";
                }
            elsif ( exists($doc_routines{$routine_name} )) {
                # the specific signature was not documented,
                # but the API name was, and 
                # doc for it does not yet exist in the .h file.
                ( $verbose ) && print STDOUT "Found doc match to API name $routine_name\n";
                $sought_signature = $api_signature;
                $sought_routine = $routine_name;
                if ($doc_counts{$routine_name} > 1) {
                    print STDOUT "Found $doc_counts{$routine_name} doc entries for routine $routine_name() but none match $api_full_name{$api_signature}\n";
                    }
                    
                &GetAPIdoc;
                }
            else {
                # doc for this routine was not found in the doc file
                print STDOUT "Doc for $routine_name() not found\n";
                $no_doc_routines{$routine_name} = 1;
                }
            }
        }
        print FILEOUT "$entry";

    }


close(FILEIN);
close(FILEOUT);
close(DOCFILEIN);

foreach $key (keys(%doc_routines)) {
    if (( ! exists($found_routines{$key})) && ( $key !~ /$dupe/ )) {
        print STDOUT "Found doc for routine $key () not found in .h file\n";
    }
}
exit 0;
########################################################################

sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
}

sub GetAPIname {
# This routine finds the name of an API routine by working backwards
# from the open parenthesis. It also extracts the "signature" of the
# routine name by removing all the spaces and punctuation.
    s|&amp;|&|g;      # fix HTML ampersands
    s|&lt;|>|g;       # fix HTML less-than
    s|&gt;|<|g;       # fix HTML greater-than
    s|//*$||g;        # strip off comment text
    s|/\**$||g;
    s|^-||;           # strip off Doxygen bullet
    $api_signature = $_;
    @words = split(' ', $_);
    $api_signature =~ s|\s*||g;  # use API name stripped of whitespace
    if ( index($api_signature, ')' ) > 0 ) {
        # truncate after close paren
        $api_signature = substr($api_signature, 0, index($api_signature, ')' ) + 1);
        }
    
    $index = 0;
    foreach $word (@words) {
        # look for open paren
        if ( $word =~ /^\(/ ) {
            # word starts with paren, routine name was prior word
            $routine_name = $words[--$index];
            last;
            }
        elsif ( $word =~ /\(/ ) {
            # word contains an open paren
            $routine_name = substr($word, 0, index($word, '('));
            last;
            }
        $index++;
        }
    $routine_name =~ s|[A-Z]+\.||; # strip off leading module name
    $routine_name =~ s|[A-Z]+::||; # strip off leading module name
    $word[$index] = $routine_name;

    $api_full_name{$api_signature} = join ( ' ', @words);
    ( $verbose ) && print STDOUT "Found routine_name $routine_name\n";
    ( $verbose ) && print STDOUT "Found api_signature $api_signature\n\n";
}

sub GetAllDocAPI {
# This routine looks for each API section in the doc file.

my $this_section = 0;
my $section_done = 0;
my $routine_found = 0;
my $doc_entry = "";
my $line_location = 0;

    seek( DOCFILEIN, $first_section, 0);
    $line_location = tell (DOCFILEIN);
    while ( $doc_entry = <DOCFILEIN> ) {
        if ( $doc_entry =~ /^\s*\/\*\*\s*$/ ) {
            # found /**
            $this_section = $line_location; #remember where we were 
                                            #when we found the start of the section
            # in each section look for the synopsis to give the API name
            $section_done = 0;
             while ((! $section_done) && ( $doc_entry = <DOCFILEIN> ))  {
                if ( $doc_entry =~ /^\s*\@par Synopsis\s*$/ ) {
                    while ((! $section_done) && ( $doc_entry = <DOCFILEIN> ))  {
                        if ( $doc_entry =~ /\(/ ) {
                            $_ = $doc_entry;
                            &GetAPIname;

                            if (( $routine_name) && ($routine_name !~ /^\s*$/ )) {
                                if ( ! exists($doc_routines{$routine_name})) {
                                    $doc_routines{$routine_name} = $this_section;
                                    $doc_counts{$routine_name} = 1;
                                    }
                                else {
                                    $doc_counts{$routine_name}++;
                                    }
                                $section_done = 1;
                                }
                            if (( $api_signature) && ($api_signature !~ /^\s*$/ )) {
                                if ( ! exists($doc_signatures{$api_signature})) {
                                    $doc_signatures{$api_signature} = $this_section;
                                    }
                                else {
                                    print STDOUT "Duplicate documentation found for $api_signature\n";
                                    $doc_signatures{$api_signature . $dupe} = $this_section;
                                    }
                                $section_done = 1;
                                }
                            } 
                        elsif (( $doc_entry =~ /^\s*@/ ) || ( $doc_entry =~ /^\s*\/\*\s*$/ )) {
                            # found some other @ usage or /*
                            $section_done = 1;
                            }
                        }
                    }
                elsif (( $doc_entry =~ /^\s*@/ ) || ( $doc_entry =~ /^\s*\*\/\s*$/ )) {
                    # found some other @ usage or */
                    $section_done = 1;
                    }

                }
            }
        $line_location = tell (DOCFILEIN); # file pointer before next read
        }
        
}

sub GetAPIdoc {
# This routine looks for a section in the doc file that matches the
# routine name found in the header file. If found, it prints the
# doc section.

my $this_section = 0;
my $section_done = 0;
my $routine_found = 0;
my $doc_entry = "";
my $line_location = 0;
my $in_code_block = 0;

    if ( exists($doc_signatures{$sought_signature})) {
        $routine_found = 1;
        seek( DOCFILEIN, $doc_signatures{$sought_signature}, 0);
        }
    elsif ( exists($doc_routines{$sought_routine})) {
        $routine_found = 1;
        seek( DOCFILEIN, $doc_routines{$sought_routine}, 0);
        }
        
    if ( $routine_found ) {
        #doc found, print it
        $found_routines{$sought_routine} = 1;       # remember we found this routine in the doc
        ( $verbose ) && print STDOUT "Found doc for $sought_routine\n\n";
        $section_done = 0;
         while ((! $section_done) && ( $doc_entry = <DOCFILEIN> ))  {
            if ( $in_code_block == 0 ) {
                # we are not within a code block, print normally with leading indents
                print FILEOUT $spaces.$doc_entry;
                if ( $doc_entry =~ /^\s*\@code/ ) {
                    $in_code_block = 1;
                    }
                }
            else {
                # we are within a code block, print without leading indents
                if ( $doc_entry =~ /^\s*\@endcode/ ) {
                    print FILEOUT $spaces.$doc_entry;   # print normally
                    $in_code_block = 0;
                    }
                else {
                    print FILEOUT $doc_entry;           # print without leading indents
                    }
                }
                
            if ($doc_entry =~ /^\s*\*\/\s*$/ ) {
                # found /*
                $section_done = 1;
                }
            }
        }
    else {
        print STDOUT "Doc for $sought_routine() not found\n";
        $no_doc_routines{$sought_routine} = 1;
       }
}
