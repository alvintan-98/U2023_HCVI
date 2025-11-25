#! /usr/bin/perl --
# -*-Perl-*-
#
# By: Todd Kemmerling
# Module: DoMerge
# Created: Nov 09, 1995
#
#    To use this script you must have a view set. This views config spec should
#    set to where you want to merge too. For example if you wish to merge
#    r5.3_spr2000 to r5.3 you do a the following. 
#    
#    1. ct setview some_view
#    2. ct setcs ~sad/ConfigSpecs/r5.3
#    3. DoMerge.pl r5.3.spr2000
#
#    

( $FromBranch ) = @ARGV ;

$ct = "/usr/atria/bin/cleartool";

@Vobs =
    (
     "/vobs/envision",
     "/vobs/src",
     "/vobs/doc",
     "/vobs/test_programs"
     );

while( @Vobs )
{
    $Vob = shift( @Vobs );
    chdir( "$Vob" );
    @VobFiles = `$ct findmerge -all -fver .../$FromBranch/LATEST -print -nxname -log /dev/null`;
    @Files = ( @Files , @VobFiles );
}

chop( @Files );

$MergeError = 0;

@FilesToMerge = @Files;

while( @FilesToMerge )
{
    $FileName = shift( @FilesToMerge );
    $command = "$ct checkout -nc $FileName";
    system( $command );
    printf("$command\n");
    $command = "$ct merge -abort -to $FileName -version .../$FromBranch/LATEST";
    printf("$command\n");
    $output = `$command`;
    if (  $output  =~ /Trivial/ )
    {
    
    }
    else
    {
	$MergeError = 1;
	printf(" $output \n ");
    }
}

if ( $MergeError != 0 )
{
    printf("Merge Failed Undo Checkouts\n");
    while( @Files )
    {
	$File = shift( @Files );
	system("$ct unco -rm $File");
    }
    printf("Merge Failed Checkouts Un-Done\n");
}
else
{
    while( @Files )
    {
	$File = shift( @Files );
	system("$ct ci -nc -ide $File");
    }
    printf("Merge Passed All Files Checked In\n");
}




