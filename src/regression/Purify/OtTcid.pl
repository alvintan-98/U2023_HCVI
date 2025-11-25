#!/bin/perl

@ps = `/usr/bin/ps -uwx | /usr/bin/grep OperatorTool | /usr/bin/grep -v grep `;
if ( $ps > 1 )
{
    printf("ERROR\n");
    exit(0);	
}

$string = $ps[0];
chop ( $string );
@words = split( ' ' , $string );
while( @words ) 
{
    $word = shift( @words );
    if ( "$word" eq "+C" )
    {
	$Tcid = shift( @words );
	printf("%d\n", $Tcid );
    }
}
exit(0);
