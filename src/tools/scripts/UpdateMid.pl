#! /usr/bin/perl
# -*-Perl-*-
#
# By: Shirley Techasaratoole
# Module: UpdateMid
# Created: Jan 21, 1998
# Description: This is for modifying .mid files of earlier version that R7.0
#

$VERSION   = "$0 Ver 1.0";
$EXTENSION = "mid";
$ORIG_EXT   = "mid.original";	## extension of the original file

sub is_mid_file
{
    local ( $a_file ) = @_;
    if( $a_file =~ /[.]mid[.]original/ ) { return 0; }
    if( $a_file =~ /[.]mid/ ) { return 1; }
    return 0;
} ## subroutine is_mid_file

sub permission_allowed
{
    local ( $a_file ) = @_;
    if( -w $a_file ) { return 1; }
    return 0;
} ## subroutine permission_allowed

sub modify_mid_file
{
    local ( $midfile, $pass, $orig_file ) = @_;
    system( "mv $midfile $orig_file" ) if( $pass == 2 );

    $stage       = 0;	## for telling which section perl is modifying.
    $curr_line   = "";
    $prev_line1  = "";
    $prev_line2  = $VERSION;	## to mark when to do a print to a file
    $line_no     = 1;
    $line_modify = 0;
    $date_modify = `date`;
    $CONST_STR   = "being modified by \"$VERSION\"";

    if( $pass == 1 )
    {
	open( in, $midfile ) || die "can't open $midfile\n"; 
    }
    else
    {
	open( in,  $orig_file ) || die "can't open $orig_file\n";
	open( out, ">$midfile" );
	print( out "// This $midfile is $CONST_STR on $date_modify" );
    }

    while( <in> )
    {
	$line_no = $line_no + 1;
	if( $stage == 1 ) ## between __FILE__, and end of constructor
	{
	    $prev_line2 = $prev_line1;
	    $prev_line1 = $curr_line;
	    $curr_line  = $_;

	    if( $_ =~ /{}+/ ) ## found the end of constructor of the mid
	    {
		$stage = 2;
		if(( $prev_line1 =~ /BUILD_ID+/ ) || 
		   ( $prev_line2 =~ /BUILD_ID+/ ))  ## Build id is included
		{
		    print( out $prev_line2 ) if( $pass == 2 );
		    print( out $prev_line1 ) if( $pass == 2 );
		}
		elsif(( $prev_line1 =~ /_SITE_+/ ) || 
		      ( $prev_line2 =~ /_SITE_+/ )) ## SITE is included
		{
		    if( $pass == 2 )
		    {
			print "\tLINE: $line_no -- adding BUILD_ID\n";
			if( $prev_line1 =~ /\)/ )
			{
			    $prev_line1 =~ s/([a-zA-Z\s])\)/\1,/;
			    print out $prev_line2;
			    print out $prev_line1;
			}
			elsif( $prev_line2 =~ /\)/ )
			{
			    $prev_line2 =~ s/([a-zA-Z\s])\)/\1,/;
			    print out $prev_line2;
			}
			print out "\t\tBUILD_ID)\t// $CONST_STR\n";
		    }
		    $line_modify = $line_modify + 1;
		}
		elsif(( $prev_line1 =~ /\"*\"/ ) || 
		      ( $prev_line2 =~ /\"*\"/ ))  ## Filter is included
		{
		    if( $pass == 2 )
		    {
			print "\tLINE: $line_no -- adding SINGLE_SITE_METHOD\n";
			print "\tLINE: $line_no -- adding BUILD_ID\n";
			if( $prev_line1 =~ /\)/ )
			{
			    $prev_line1 =~ s/([a-zA-Z\"\s])\)/\1,/;
			    print out $prev_line2;
			    print out $prev_line1;
			}
			elsif( $prev_line2 =~ /\)/ )
			{
			    $prev_line2 =~ s/([a-zA-Z\"\s])\)/\1,/;
			    print out $prev_line2;
			}
			print out "\t\tSINGLE_SITE_METHOD,\t// $CONST_STR\n";
			print out "\t\tBUILD_ID)\t// $CONST_STR\n";
		    }
		    $line_modify = $line_modify + 2;
		}
		elsif(( $prev_line1 =~ /Method::/ ) ||
		      ( $prev_line2 =~ /Method::/ )) ## evm_BaseMethod::
		{
		    if( $pass == 2 )
		    {
			print "\tLINE: $line_no -- adding \"\"\n";
			print "\tLINE: $line_no -- adding SINGLE_SITE_METHOD\n";
			print "\tLINE: $line_no -- adding BUILD_ID\n";
			if( $prev_line1 =~ /\)/ )
			{
			    $prev_line1 =~ s/\)(\s*)\)/\),/;
			    print out $prev_line2;
			    print out $prev_line1;
			}
			elsif( $prev_line2 =~ /\)/ )
			{
			    $prev_line2 =~ s/\)(\s*)\)/\),/;
			    print out $prev_line2;
			}
			print out "\t\t\"\",\t// $CONST_STR\n";
			print out "\t\tSINGLE_SITE_METHOD,\t// $CONST_STR\n";
			print out "\t\tBUILD_ID)\t// $CONST_STR\n";
		    }
		    $line_modify = $line_modify + 3;
		}
		print( out $curr_line ) if( $pass == 2 );
	    } ## if the constructor is encountered
	    elsif( $prev_line2 ne $VERSION )
	    {
		print( out $prev_line2 ) if( $pass == 2 );
	    }
	} ## if stage 1
	elsif( $_ =~ /\"*.cxx\",/ )  ## modify to __FILE__, and go to stage 1
	{ 
	    $stage = 1;
	    $line_modify = $line_modify + 1;
	    if( $pass == 2 )
	    {
		$my_str = $_;
		$my_str =~ s/\s+//;
		$my_str =~ s/(\"*.cxx\")(,)/\1/;
		$my_str =~ s/\n//;
		print out "\t\t__FILE__,\t// $CONST_STR\n";
		print "\tLINE: $line_no -- changing $my_str to __FILE__\n";
	    }
	}
	elsif( $_ =~ /__FILE__,/ )    ## __FILE__, section is found
	{
	    $stage = 1;
	    print out $_;
	}
	elsif( $_ =~ /(_MidData)([\s\Sa-zA-Z0-9_]+)(_mid;)/ )
	{
	    if( !( $_ =~ /static/ ))   ## no static in front
	    {
		$line_modify = $line_modify + 1;
		if( $pass == 2 )
		{
		    $my_str = $_;
		    $my_str =~ s/\s\S//;
		    $my_str =~ s/\n//;
		    print out "static $_";
		    print "\tLINE: $line_no -- prepanding \'static\' to $_\n";
		} ## if pass is 2
	    } ## if no 'static'
	    else
	    {
		print out $_;
	    }
	}
	elsif( $pass == 2)
	{ 
	    print out $_;
	}
    } #while

    close $midfile;
    close $orig_file if( $pass == 2 );

    ($dev,$ino,$mode) = stat $orig_file if( $pass == 2 );
    chmod (( $mode & 0777 ), $midfile ) if( $pass == 2 );
    return $line_modify;
} ## subroutine modify_mid_file

sub processing_update
{
    local ( $directory, $midfile, $check_only ) = @_;
    if( &is_mid_file( $midfile ) == 0 ) { return 0; }

    print "Processing........ $directory/$midfile\n\n";

    if(( $check_only == 0 ) && ( &permission_allowed( $midfile ) != 1 ))
    {
	print "\t>>> Permission to modify the file is denied. <<<\n\n";
	print "-------------------------------------------------------------\n";
	return 0;
    } ## check ther permission

    $result = &modify_mid_file( $midfile, 1 );
    if( $result <= 0 )
    {
	print "\tThe file has already been modified for Dynamic-Linked.\n\n";
	print "-------------------------------------------------------------\n";
	return 0;
    }

    print "\tThere ";
    print "is $result place " if( $result == 1 );
    print "are $result places " if( $result > 1 );
    print "to be modified in the file.\n\n";
    $orig = $midfile;
    $orig =~ s/([a-zA-Z0-9]).$EXTENSION/\1.$ORIG_EXT/;
    if( -f $orig )
    {
	print "\tThe $orig exists.  Unable to move the original content of\n";
	print "\t$midfile to $orig.\n\n";
	print "-------------------------------------------------------------\n";
	return 0;
    }

    if( $check_only == 0 )
    {
	print "\tThe original content of file is being saved in $orig.\n\n";
	$ans = &modify_mid_file( $midfile, 2, $orig );
    }

    print "-------------------------------------------------------------\n";
    return 1;
} ## subroutine processing_update

if(( $ARGV[0] eq "" ) || (( $ARGV[0] eq "-c" ) && ( $ARGV[1] eq "" )))
{
    print "\nUsage:\tUpdateMid.pl  [-c] a_list_of_mid_filenames\n";
    print "     -c\tto check the list of mid files to be updated\n\n";
    print "  Since enVision system has moved from Static-Linked Application\n";
    print "Methods to the Dynamic-Linked Application Method, the .mid files\n";
    print "for those methods have to be modified.\n\n";
    print "  This is a one time operation.  The argument(s) given can be a\n";
    print "list of directories and/or filenames.  The original .mid file has\n";
    print ".mid.original as an extension.\n\n";
    print "  The changes made to a file will be displayed.  The line number\n";
    print "given is for easy references, however, this is an approximation\n";
    print "to the line in the file.\n\n";
    exit;
}

$cur_dir    = $ENV{ 'PWD' };
$check_only = 0;

foreach $ii ( @ARGV )
{
    if( $ii eq "-c" )
    {  
	$check_only = 1;
    }
    elsif( -d $ii )
    {
	opendir( dir_handle, $ii ) || die "can't open $ii\n";
	@allfiles = readdir dir_handle;
	closedir dir_handle;
	chdir $ii;
	foreach $a_file ( @allfiles )
	{
	    $result = &processing_update( $ii, $a_file, $check_only );
	}
	chdir $cur_dir;
    }
    elsif( -r $ii )
    {
	$result = &processing_update( ".", $ii, $check_only );
    }
}
