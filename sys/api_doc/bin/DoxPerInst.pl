#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] -f[ile] <file name> -o[utput] <file name> [ -v[erbose] ]

 This specialized script reads Doxygen content to figure out what
 APIs are valid on which instruments. It then produces Doxygen content
 to cross-reference to the API help on a per-instrument basis.

 If not specified, the output file is the input_file.perInst

 -file    The file to be cross-referenced
 -output  File to contain per-instrument Doxygen cross-references to APIs
 -verbose Print a lot
 
"  
}

my $got_file=0;
my $got_out_file=0;
my $verbose = 0;
my $in_filename;
my $out_filename;
my $indent_sw = 0;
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
    
    elsif ($arg =~ /-o(utput)?/ ) {
        if (@ARGV) {
            $out_filename=shift (@ARGV);
            $got_out_file = 1;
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
my $in_synopsis_block = 0;
my $got_synopsis_block = 0;
my $in_table = 0;
my $in_row = 0;
my $in_header = 0;
my $col_count = 0;
my @words;
my $indent = "";
my $entry = "";
my $prior_line = "";
my $API_name = "";
my $routine_name = "uninit routine name";
my $prev_routine_name = "uninit routine name";
my @instruments = "";
my $instrument = "";
my %supported;
my @skip = 0;
my $error_count = 0;
my $pin_row = 0;
my $pin_row_pos = 0;
my $pin_row_redo = 0;
my $pin_row_col = 0;
my $in_startcell= 0;

my @groupNames;
my $currentGroup = "uninitGroupName";
my %groupTitles;
my %groupAPIs;
my %groupAPIsOL;

my $FILEIN;
my $FILEOUT;
my $prefix = "\nFile $in_filename :";


&File_open;

while ( $entry = <FILEIN> ) {
    # Parse synopsis for API, parse tables for
    # supported instruments.
    
    &Get_non_empty_line; # prohibit empty lines
    if ( $entry ) {
        &Groups;
        &Synopsis;
        &Table;
        }
    }
close(FILEIN);

&GenerateDoxygen;    

close(FILEOUT);

exit $error_count;
########################################################################
sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
    }

sub PostWarning {
# argument is printed as a warning message
    print STDERR "$0: Warning - $_[0] \n";    
    $error_count++;
    }

sub Get_non_empty_line {
    while (($entry ) && ( $entry =~ /^\s*$/ )) {
        # Fetch lines until one has content
        $entry = <FILEIN>;
        }
    }

sub GetInstrumentName {
# extract the instrument name from the Doxygen
# @stackheader6{ D,P,I,N,9,6 }
    $instrument = "";
    if ( $entry =~ /^\s*\@stackheader\d+\{/ ) {
        $_ = $entry;
        chomp;
        s|^\s*\@stackheader\d+\{||;
        s|\s*||g;
        s|,,| |g;
        s|,||g;
        s|\}||;
        $instrument = $_;
        }
    elsif ( $entry =~ /^\s*\@stackheader[A-Z]+/ ) {
        $_ = $entry;
        chomp;
        s|^\s*\@stackheader||;
        s|\s*||g;
        $instrument = $_;
        }
    elsif ( $entry =~ /^\s*\@header\{/ ) {
        # formatted with HTML markup, or plain text
        $_ = $entry;
        chomp;
        s|^\s*\@header\{\s*||;
        s|\s*\}\s*||;
        s|</?center>||g;
        s|<br>||g;
        s|&amp;|&|g;
        $instrument = $_;
        }
}


sub GetAPIname {
# This routine finds the name of an API routine by working backwards
# from the open parenthesis.
    s|&amp;|&|g;      # fix HTML ampersands
    s|&lt;|>|g;       # fix HTML less-than
    s|&gt;|<|g;       # fix HTML greater-than
    s|//*$||g;        # strip off comment text
    s|/\**$||g;
    s|^-||;           # strip off Doxygen bullet
    
    if ( $_ =~ /\(/ ) {
        @words = split(' ', $_);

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
    } 
    else {
        # no open parenthesis, presume it is on next line
        @words = split(' ', $_);
        $routine_name = $words[@words - 1];
    }
    $routine_name =~ s|[A-Z]+\.||; # strip off leading module name
    $routine_name =~ s|[A-Z]+::||; # strip off leading module name
    $word[$index] = $routine_name;
    
    if (! exists($groupAPIs{$currentGroup}) ) {
    	( $verbose ) && print STDOUT "Defining empty group $currentGroup\n";
    	$groupAPIs{$currentGroup} = { } ;
        $groupAPIsOL{$currentGroup} = [ ];
        }
    if (! exists($groupAPIs{$currentGroup}{$routine_name}) ) {
    	$groupAPIs{$currentGroup}{$routine_name} = 1;
        push(@{$groupAPIsOL{$currentGroup} }, $routine_name);
        if ( $verbose ) {
            print STDOUT "Saved routine_name $routine_name\n";
            print STDOUT "Routine names this group:\n";
            foreach $i (0 .. $#{$groupAPIsOL{$currentGroup}} ) {
               print STDOUT $groupAPIsOL{$currentGroup}[$i].", ";
               }
            print STDOUT "\n";
            } 
        }

    ( $verbose ) && print STDOUT "Found routine_name $routine_name\n";
}


sub File_open {
    if ($got_file) {
        open(FILEIN, "<$in_filename")  || die "$0 ERROR!: Could not open file for reading\n    $in_filename,\n   - quitting\n";

        if ($got_out_file) {
                open(FILEOUT, ">$out_filename")  || die "$0 ERROR!: Could not open file for writing\n    $out_filename,\n   - quitting\n";
            }
            else {
                open(FILEOUT, ">$in_filename.perInst")  || die "$0 ERROR!: Could not open file for writing\n    $in_filename.perInst,\n   - quitting\n";
            }
        select FILEOUT;
        }
    else {
        $error_msg = "Error! Input file not specified";
        &Bailout;
        }
    }

sub Groups {
    if ($entry =~ /\s*[\@\\](def|addto)group\s*/ ) {
    	# found a Doxygen group name definition
        ($verbose) && print STDOUT "$entry";
        ($verbose) && print STDOUT "Found group definition\n";
        my @getGroup = split(/group\s*/, $entry);
        my @getNames = split(/\s+/, $getGroup[1]);
        $currentGroup = shift(@getNames);
        ($verbose) && print STDOUT "Found group $currentGroup\n";
        ($verbose) && print STDOUT "getnames is @getNames\n";
        if (! exists($groupTitles{$currentGroup})) {
        	$groupTitles{$currentGroup} = join(" ", @getNames);
            push (@groupNames, $currentGroup);
        	($verbose) && print STDOUT "Added group $currentGroup to list\n";
        	($verbose) && print STDOUT "Added group title to list: $groupTitles{$currentGroup}\n";
        }
    }
}

sub Synopsis {
    # Synopsis should be the first block after the leading /**
    if ( $in_synopsis_block ) {
        
        if ($entry =~ /^\s*\@/ ) {
            # in Synopsis until we reach @something
            $in_synopsis_block = 0;
            if ( $routine_name ) {
                $got_synopsis_block = 1;
            	}
            else {
            	&PostWarning("Synopsis found but no API found, after $prev_routine_name");
            	}
            }
        else {
            # in Synopsis
            if ($entry =~ /[A-Z][A-Z]+\.[A-Z][a-zA-Z0-9]*/ ) {
                # entry includes an API name
                # get module name from syntax synopsis:
                $entry =~ s|^\s*||; 
                $entry =~ s|</?[Tt][RrDd]>||g;  # sometimes the syntax is displayed in a table
                ($verbose) && print STDOUT "$entry";
                $str_index = index($entry, " ");
                $dot_index = index($entry, '.');
                if (($str_index > 0 ) && ( $str_index < $dot_index )) {
                    $str_index = rindex($entry, " ", $dot_index);
                    $module_name = substr($entry, $str_index+1, $dot_index-$str_index-1);
                    }
                else {
                    $module_name = substr($entry, 0, $dot_index);
                    }
                $module_name =~ s|\s*-\s*||;
                $module_name =~ s|\s*||;
                ($verbose) && print STDOUT "$entry";
                ($verbose) && print STDOUT "str_index is $str_index, dot is $dot_index, module_name is $module_name\n";            
                $module_unknown = 0;
                $_ = $entry;
                my $temp_name = $routine_name;
                &GetAPIname ;
                if (($temp_name) && ( $temp_name ne $routine_name)) {
                	&PostWarning("Multiple API names found $routine_name $temp_name") }                
                }
            }
        }
    elsif (($entry) && ( $entry =~ /^\s*\@par\s+Synopsis\s*$/ )) {
        $in_synopsis_block = 1;
        ($verbose) && print STDOUT "Found a Synopsis section in $entry";
        $prev_routine_name = $routine_name;
        $routine_name = "";
        }
    }

sub Table {

    if (($entry) && ( $in_table ) && ( $got_synopsis_block )){
        while (( $entry =~ /{/ ) && ( $entry !~ /}/ )) {
            $_ = <FILEIN>;
            chomp;
            chomp($entry );
            $entry = $entry . $_  . "\n";
            }
        
        if (( $entry =~ /^\s*\@endtable\s*/ )) {
            ($verbose) && print STDOUT "$pin_row Found an EndTable section in $entry";
			#Disable pin row disqualify if ( $pin_row ) {
			if ( 0 ) {
                # only row had pins, need to redo and keep it
            	($verbose) && print STDOUT "$pin_row Found a pin row redo, column $pin_row_col\n";
                $pin_row = 0;
                $pin_row_redo = 1;
                $col_count = $pin_row_col+1;
                @skip = 0;
                seek(FILEIN, $pin_row_pos, 0);         
                }
            else {
                $in_table = 0;
                $pin_row_redo = 0;
                $got_synopsis_block = 0;
                ($verbose) && print STDOUT "Found instruments @instruments support API $routine_name\n";
                ($verbose) && print STDOUT "-----------------------\n";
                @instruments = "";
                }
            }
        elsif ( $entry =~ /^\s*\@startrow\s*$/ ) {
            $in_row++;
            $pin_row = 0;
            $col_count = 0;
            ($verbose) && print STDOUT "$pin_row Found startrow\n";
            }
        elsif ( $entry =~ /^\s*\@startcell\s*$/ ) {
            $in_startcell= 1;
			}
        elsif ( $entry =~ /^\s*\@endcell\s*$/ ) {
            $in_startcell= 0;
            $col_count++;
			}
        elsif (( $in_row == 1 ) && ( $entry !~ /^\s*\@endrow\s*$/ )) {
            # in the table header, get the instrument names
            if ( ($col_count >= 3) || ( $entry =~ /^\s*\@stackheader\d+\{/ ) || ( $entry =~ /^\s*\@stackheader[A-Z]+/ )) {
                # found likely instrument name
                ($verbose) && print STDOUT "Found likely instrument name, at column $col_count,$entry\n";
                &GetInstrumentName;
                ($verbose) && print STDOUT "Got instrument name, at column $col_count,$instrument\n";
                $instruments[$col_count] = $instrument;
                $skip[$col_count] = 0;
                }
            else {
                $instruments[$col_count] = "";
                $skip[$col_count] = 1;
                }
            if (! $in_startcell ) {
                $col_count++;}
            }
        elsif (( $in_row > 1 ) && ( $entry !~ /^\s*\@endrow\s*$/ )) {
            # later in the table, look for instrument support
            if ( ! $skip[$col_count] ) {
                if (( $pin_row == 0 ) && 
                    (( $entry =~ /^\s*\@cell\{\s*[XD]\s*\}\s*$/ ) || 
                    (( $entry =~ /^\s*\@stackcell\d+\{/ ) && ( $entry =~ /X/ )))
                    ) {
                    # API supported on this instrument
                    $skip[$col_count] = 1;                    
                    if (! exists($supported{$instruments[$col_count]}) ) {
    	                $supported{$instruments[$col_count]} = { } ;
                    	}
                    if (! exists($supported{$instruments[$col_count]}{$routine_name}) ) {
    	                $supported{$instruments[$col_count]}{$routine_name} = 1;
                    	}
                    ($verbose) && print STDOUT "$pin_row $col_count API $routine_name is supported APIs for $instruments[$col_count] \n";
                    }
                }
#            elsif ((! $pin_row_redo) && ( $entry =~ /^\s*\@cell\{\s*Pin.*\}\s*$/ )) {
#                	$pin_row = 1;
#                    $pin_row_col = $col_count;
#                    $pin_row_pos = tell(FILEIN);
#                    ($verbose) && print STDOUT "$pin_row Found a pin row in $entry\n";
#                }
            if (! $in_startcell ) {
                $col_count++;}
            }
        }
    elsif (( $entry =~ /^\s*\@starttable\s*$/ ) 
            && ( $got_synopsis_block )) {
        ($verbose) && print STDOUT "Found a Table section in $entry";
        if ($in_table) {
        	print STDERR "Reached starttable without endtable, after $routine_name\n"
            }
        $in_table = 1;
        $in_row = 0;
        $col_count = 0;
        @skip = 0;
        }
    }

sub GenerateDoxygen {

my $ind = "   ";
my $instr_token = "";
my $instr_tag = "";
my @diamondInstr = "";
my @XSeriesInstr = "";
my @DiamondxInstr = "";
my $DiamondxInstrStr = "";
my @nonnativeInstr = "";
my $nonnativeInstrStr = "";
my @instrKeys = "";
my $platform = "";
my $platform_token = "";
my $short_platform_token = "";
  
    print FILEOUT "/** \@defgroup ".$module_name."_PerInst ".$module_name." APIs by Instrument\n";
    print FILEOUT "\@{\n";
    print FILEOUT "\@ingroup ".$module_name."APIs\n";
    print FILEOUT "*/\n";
    
    foreach $instrument (sort keys %supported) {
        if ( length($instrument)) {
            if ( ($instrument =~ /DPIN/ ) || ($instrument =~ /VIS16/ ) ||
                 ($instrument =~ /MW/ ) || ($instrument =~ /DPS16/ ) ||
                 ($instrument =~ /HDVI/ ) ||($instrument =~ /Nighthawk/ ) || 
                 ($instrument =~ /NH/ )) {
                push @diamondInstr, $instrument;
                }
            elsif ( ($instrument !~ /x/ ) && 
                 (($instrument =~ /FX/ ) || ($instrument =~ /VI16/ ) ||
                 ($instrument =~ /OVI/ )  || ($instrument =~ /HVVI/ ) ||
                 ($instrument =~ /QFVI/ ) || ($instrument =~ /QTMP/ ) ||
                 ($instrument =~ /RF16/ ) || ($instrument =~ /PPVI/ ) ||
                 ($instrument =~ /DCTM/ ) || ($instrument =~ /HR/ ) ||
                 ($instrument =~ /VS1K/ ) )) {
                push @XSeriesInstr, $instrument;
                }
            else {
                push @DiamondxInstr, $instrument;
                if (($instrument =~ /HSB/ ) || ($instrument =~ /SWG/ ) ||
                   ($instrument =~ /HSIO/ ) || ($instrument =~ /DragonRF/ ) ) {
                   # collect X-Series instruments also ported to Diamondx
                   push @nonnativeInstr, $instrument;
                   }
                }
            }
        }
    $nonnativeInstrStr = join(":",@nonnativeInstr);
    $DiamondxInstrStr =join(":",@diamondInstr);
    
    foreach $platform ( "Diamondx", "Diamond", "X-Series" ) {
        if ( $platform eq "Diamond" ) {
            @instrKeys = @diamondInstr;
            $platform_token = $platform;
            }
        elsif ( $platform eq "X-Series" ) {
            @instrKeys = sort (@XSeriesInstr, @nonnativeInstr);
            $platform_token = $platform;
            $platform_token =~ s|-||;
            $short_platform_token = "X_";
            }
        elsif ( $platform eq "Diamondx" ) {
            @instrKeys = sort (@DiamondxInstr, @diamondInstr);
            $platform_token = $platform;
            $short_platform_token = "Dmdx_";
            }
        print FILEOUT "/** \@defgroup ".$module_name."_PerInst_".$platform_token." ".$platform." ".$module_name." Instruments\n";
        print FILEOUT "\@{\n";
        print FILEOUT "\@ingroup ".$module_name."_PerInst\n";
        print FILEOUT "*/\n";
        
          
        foreach $instrument ( @instrKeys ) {
            if ( length($instrument)) {
                $instr_token = $instrument;
                $instr_token =~ s|\s*||g;
                $instr_token =~ s|&||g;
                $instr_token =~ s|-||g;
                $instr_token =~ s|_||g;
                $instr_token =~ s|/||g;

                $instr_tag = $instrument;
                $instr_tag =~ s|_| |g;
                
                if ((( $platform eq "X-Series" ) && ( index ($nonnativeInstrStr,$instrument)>0)) || 
                   (( $platform eq "Diamondx" ) && ( index ($DiamondxInstrStr,$instrument)>0))) {
                    # Instrument for this platform is a copy from another platform
                    print FILEOUT $ind."/** \@defgroup ".$short_platform_token.$module_name."_".$instr_token." ".$instr_tag."-Valid ".$module_name." APIs\n";
                    print FILEOUT $ind."\@ingroup ".$module_name."_PerInst_".$platform_token."\n";
                    print FILEOUT $ind."\@copydetails ".$module_name."_".$instr_token."\n";
                	}
                else {
                	# instrument APIs get listed in this platform

                    print FILEOUT $ind."/** \@defgroup ".$module_name."_".$instr_token." ".$instr_tag."-Valid ".$module_name." APIs\n";
                    print FILEOUT $ind."\@ingroup ".$module_name."_PerInst_".$platform_token."\n";
                    print FILEOUT $ind."\@par ".$instr_tag." Reference Information\n";
                    print FILEOUT $ind.$ind."- <a href=\"ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=".$instrument."&topic=section_".$instrument."Hardware\">".$instrument." Hardware Description</a>\n";
                    print FILEOUT $ind.$ind."- <a href=\"ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=".$platform."_Specifications&topic=section_".$instrument."Specifications\">".$instrument." Specifications</a>\n";
                    print FILEOUT "\n";
                    print FILEOUT $ind."<hr>\n";

                    foreach $group (@groupNames) {
                        my $OK_to_print = 0;
                        foreach $i (0 .. $#{ $groupAPIsOL{$group}}) {
                            # check to see if this instrument supports any APIs in this group
                            $routine_name = $groupAPIsOL{$group}[$i];
                            if ( exists($supported{$instrument}{$routine_name}) ) {
                			    $OK_to_print = 1;
                                last;
                           }
                        }
                        if ($OK_to_print) {
                            print FILEOUT $ind."\@par ".$groupTitles{$group}."\n";
                            foreach $i (0 .. $#{ $groupAPIsOL{$group}}) {
                               $routine_name = $groupAPIsOL{$group}[$i];
                               if ( exists($supported{$instrument}{$routine_name}) ) {
                    		        print FILEOUT $ind.$ind."- \@ref UTL_".$module_name."::".$routine_name."() \"".$routine_name."\"\n";
                               }
                            }
                        }
                    }
                }
                print FILEOUT $ind."*/\n";
            }
        }
        print FILEOUT "/** \@} */\n\n";
    }
    print FILEOUT "/** \@} */\n";
   
}
