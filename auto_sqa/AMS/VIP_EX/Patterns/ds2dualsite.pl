#!/usr/bin/perl
#
#   File name : ds_add_read_tset.pl
#   Purpose   : creates a read cycle tset and applies it to read vectors.
#   History   :
#   01202004 ajw 
#
#   Limitations:
#       o  
#       o
#
#====== Fixed ========================================================================
#           
#   
#   
#   
#   
#   
#====== ToDo =========================================================================
#   
#   
#====== EXIT Codes ===================================================================
#		
#		0	=> PROGRAM RAN TO COMPLETION NO ERRORS
#		1	=> COMMAND LINE ERROR
#					Not all of the required parameters were found.
#
#		255	=> SEGMENTATION FAULT
#

require "ctime.pl";

$rev     = 'R0.1';

$path = $0;
$path =~ s,/[^/]*$,,;                       # extract the path of this Perl script
push(@INC, join('', $_, $path));            # add this path to look for 'require'd' Perl files 

$start_conversion_time = $^T;
$start_time = &ctime($start_conversion_time);
$start_time =~ s/\n//;

# --------------------------------- global data structures ---------------------------------
#local ();

# --------------------------------- global variables ---------------------------------

#d print "path:$path\n";

# --------------------------------- main ---------------------------------

$SIG{'SEGV'} = 'handler';
                        
# Establish common environment conditions
# $* = 1;                   # Enable multi-line matching
$; = '.';		    # Define array separator
# $/ = ");";


# Command line processing
$command_line = join(' ', @ARGV);

$command_line =~ (s/-path ([^-]*)//i) && do {
    $cmd_opt{'path'} = $1;
    $cmd_opt{'path'} =~ s/\s*//g;                                   # remove all spaces
};
$command_line =~ (s/-debug\s*(\d*)//i) && do {
    $debug = $1;
    if ($debug eq '') { $debug = 1; }
};
$command_line =~ (s/-verbose\s*(\d*)//i) && do {
    $verbose = $1;
    if ($verbose eq '') { $verbose = 1; }
};
@cmd_line = split(' ', $command_line);

if (scalar(@cmd_line) == 0) { &Useage; }


#GET DS PATH and ALL GENERATED FILES WILL BE PLACED HERE
	$ds_path   = $cmd_line[0];
	$ds_path   =~ s,/[^/]*$,,;                       # extract the path of this Perl script
	$ds_path   = $ds_path.'/';

    $dsfile = $cmd_line[0];
    $newfile = "new/" . $dsfile ;
    $dsfile =~ /(.*).ds$/ ;
    $patname = $1 ;
    
	&debug_info( "Reading DS File : $dsfile" );
    open(DS ,   $dsfile  ) || die "Error: Couldn't open DS  File : \'$dsfile\'\n";
   	open(NEW, ">$newfile") || die "Error: Couldn't open NEW File : $newfile for output\n";


    #-----------------------------------------------------------------------------------------
    # Initialise Arrays
    #-----------------------------------------------------------------------------------------
    @DisablePins     = ( 11 );            # position of the pins in the pattern data.
    $Vector_Cnt      = 0 ;
    #-----------------------------------------------------------------------------------------

    while ( <DS> ) {

        $line_buf = $_;

        if ( $line_buf =~ /^;/ )       # commented out
        {
        }
        elsif ( $line_buf =~ /\.chmap/ ) 
        {
        }
        elsif ( $line_buf =~ /\.eva/ ) 
        {
        }
        elsif ( $line_buf =~ /\.weva/ ) 
        {
        }
        #-------------------------------------------------------------------------------------
        # Pattern definition => no more chmap or tset info
        #-------------------------------------------------------------------------------------
        elsif ( $line_buf =~ /\.pattern/ ) 
        {
        }
        #-------------------------------------------------------------------------------------
        # Collect Vector Data
        #-------------------------------------------------------------------------------------
        elsif ( $line_buf =~ /^\w+:$/ ) # label lines 
        {
        }
        elsif ( $line_buf =~ /^(rep\s+\w+\s+|cjmp DM .\s+|cjmp\s+\w+\s+|jmp\s+\w+\s+|lcnt\s+\w+\s+|endl\s+\w+\s+|cjsr\s+\w+\s+|jsr\s+\w+\s+|[\w+:]+\s+|\s+|)([ HL10MWVT-]+)(T=.*$)/ ) 
        {

            $ucode   = $1;
            $pattern = $2;
            $comment = $3;
            #print $ucode   . "\n";
            #print $pattern . "\n";
            #print $comment . "\n";

            
            #---------------------------------------------------------------------------------
            # Generate Sliced Vector Data
            #---------------------------------------------------------------------------------
	        $NewPattern = "" ;
            @patternarray = split('',$pattern);
        	for( $i=0 ; $i < @patternarray ; $i++ )
            {
                #print $patternarray[$i]  . "\n";
                
                $NewPattern = $NewPattern . $patternarray[$i] . $patternarray[$i] ;
        	}

            $line_buf = $ucode.' 'x (40 - length($ucode)) . $NewPattern . " "                 . $comment ."\n";
            $Vector_Cnt++ ;
            #---------------------------------------------------------------------------------

        }
        elsif ( $line_buf =~ /^(rep\s+\w+\s+|cjmp DM .\s+|cjmp\s+\w+\s+|jmp\s+\w+\s+|lcnt\s+\w+\s+|endl\s+\w+\s+|cjsr\s+\w+\s+|jsr\s+\w+\s+|[\w+:]+\s+|\s+|)([ HL10MWVT-]+)(W1=.*$)/ ) 
        {

            $ucode   = $1;
            $pattern = $2;
            $comment = $3;
            #print $ucode   . "\n";
            #print $pattern . "\n";
            #print $comment . "\n";

            
            #---------------------------------------------------------------------------------
            # Generate Sliced Vector Data
            #---------------------------------------------------------------------------------
	        $NewPattern = "" ;
            @patternarray = split('',$pattern);
        	for( $i=0 ; $i < @patternarray ; $i++ )
            {
                #print $patternarray[$i]  . "\n";
                
                $NewPattern = $NewPattern . $patternarray[$i] . $patternarray[$i] ;
        	}

            $line_buf = $ucode.' 'x (40 - length($ucode)) . $NewPattern . " "                 . $comment ."\n";
            $Vector_Cnt++ ;
            #---------------------------------------------------------------------------------

        }
#       elsif ( $line_buf =~ /^(rep\s+\w+\s+|cwait \w+\s+|cjmp \w{2} .\s+|cjmp DM .\s+|cjmp !C2\s+\w+\s+|cjmp\s+\w+\s+|jmp\s+\w+\s+|lcnt\s+\w+\s+|endl\s+\w+\s+|cjsr\s+\w+\s+|jsr\s+\w+\s+|[\w+:]+\s+|\s+|)([ HL10MWVT-]+)(.*$)/ ) 
        elsif ( $line_buf =~ /^(rep\s+\w+\s+|cwait \w+\s+|cjmp \w{2} .\s+|cjmp !\w{2} .\s+|cjmp !\w{2} \w+\s+|cjmp \w{2} \w+\s+|jmp\s+\w+\s+|lcnt\s+\w+\s+|endl\s+\w+\s+|cjsr\s+\w+\s+|jsr\s+\w+\s+|[\w+:]+\s+|\s+|)([ HL10MWVT-]+)(.*$)/ ) 
        {

            $ucode   = $1;
            $pattern = $2;
            $comment = $3;
            #print $ucode   . "\n";
            #print $pattern . "\n";
            #print $comment . "\n";

            
            #---------------------------------------------------------------------------------
            # Generate Sliced Vector Data
            #---------------------------------------------------------------------------------
	        $NewPattern = "" ;
            @patternarray = split('',$pattern);
        	for( $i=0 ; $i < @patternarray ; $i++ )
            {
                #print $patternarray[$i]  . "\n";
                
                $NewPattern = $NewPattern . $patternarray[$i] . $patternarray[$i] ;
        	}

            $line_buf = $ucode.' 'x (40 - length($ucode)) . $NewPattern . " "                 . $comment ."\n";
            $Vector_Cnt++ ;
            #---------------------------------------------------------------------------------

        }
        #-------------------------------------------------------------------------------------
        # Anything else
        #-------------------------------------------------------------------------------------
        else
        {
        }

        $line_buf =~ s/W1=start/W1=start W9=start/;
        $line_buf =~ s/W1=next/W1=next W9=next/;
        $line_buf =~ s/W1=shift/W1=shift W9=shift/;

        $line_buf =~ s/A1=start/A1=start A9=start/;
        $line_buf =~ s/A1=next/A1=next A9=next/;
        $line_buf =~ s/A1=shift/A1=shift A9=shift/;
        $line_buf =~ s/A1=shftst/A1=shftst A9=shftst/;

        $line_buf =~ s/A2=start/A2=start A9=start/;
        $line_buf =~ s/A2=next/A2=next A9=next/;
        $line_buf =~ s/A2=shift/A2=shift A9=shift/;
        $line_buf =~ s/A2=shftst/A2=shftst A9=shftst/;

  	    print NEW    $line_buf  ;
       	&debug_info( $line_buf );

        
    }


	close(NEW);
    close(DS);

	$stop_conversion_time = time;
	$stop_time = &ctime($stop_conversion_time);
	$stop_time =~ s/\n//;
	$conversion_time = time - $start_conversion_time ;

	&debug_info( "Conversion Done in : $conversion_time seconds\n");

exit 0;

# end of main program
 
# -------------------------------------------------------------------------
sub debug_info {
	if ( $verbose || $debug ) {
		print "$_[0]";
	}
}
 
# -------------------------------------------------------------------------
sub fnum { # number to be formated
	return sprintf("%1.3e",$_[0]);
}
 
# -------------------------------------------------------------------------
sub tab { # text , tabulation

	return $_[0].";";
#	return $_[0].' 'x ($_[1] - length($_[0])) ;
}
 
# -------------------------------------------------------------------------
sub numerically { $a <=> $b; }
 

# -------------------------------------------------------------------------
sub initialize_global_arrays {
}
 
# -------------------------------------------------------------------------
sub initialize_arrays {
}

# -------------------------------------------------------------------------
sub get_next_line {
    $line_buf = <DS>;
}

# --------------------------------------------------------------------------
sub Useage {
    print "Useage:\n";
    print "\tds_slice.pl yyy.ds [-debug] [-verbose]\n";
    print "\t\t-debug\n";
    print "\t\t\tDisplay all process information\n";
    print "\t\t-verbose or -debug\n";
    print "\t\t\tDisplay all information\n";

    exit 1;
}

# --------------------------------- handler ---------------------------------
sub handler {
	local ($sig) = @_;
	print "Segmentation fault\n";
	exit 255 ;
}

# --------------------------------- end of program ---------------------------------
