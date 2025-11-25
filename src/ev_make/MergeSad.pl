#! /usr/bin/perl --
# -*-Perl-*-
#
# By: Todd Kemmerling
# Module: CheckImport
# Created: Aug 04, 1995
#

sub VobDir {
    local ($dir) = @_;
    @segments = split(/\//,$dir);
    $fpath = ".";
    $path = shift( @segments );
    while ( @segments )
    {
	$path = shift( @segments );
	if ( @segments )
	{
	    $fpath = "$fpath/$path";
	}
    }
    return $fpath;
}

$home = "/net/ausp3/sad/project/bl8/master";
chdir ( "$home" );
printf("Generating File List\n");
@files = `find . -type f -print`;
printf("File List Complete\n");
chop( @files );
chdir ( "/vobs/src" );
while( @files )
{
    $file = shift( @files );
    if ( ! -e $file )
    {
	$dir = &VobDir( $file );
	printf("cleartool co -nc $dir\n");
	system("cleartool co -nc $dir");
	printf("/bin/cp $home/$file $file\n");
	system("/bin/cp $home/$file $file");
	printf("cleartool mkelem -ci -nc $file\n");
	system("cleartool mkelem -ci -nc $file");
	printf("cleartool ci -nc $dir\n");
	system("cleartool ci -nc $dir");
    }
    else
    {
	if ( system("/bin/diff $file $home/$file"))
	{
	    printf("cleartool co -nc $file\n");
	    system("cleartool co -nc $file");
	    printf("/bin/cp $home/$file $file\n");
	    system("/bin/cp $home/$file $file");
	    printf("cleartool ci -nc $file\n");
	    system("cleartool ci -nc $file");
	}
    }
}

