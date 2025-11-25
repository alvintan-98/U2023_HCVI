#!/bin/perl


$busy = 3;



while ( $busy > 0 )
{
    sleep( 60 );
    $busy = 3;
    printf("Checking For Idle State\n");
    @Ev  = `/usr/bin/ps -uwx | /usr/bin/grep Ev_exec | /usr/bin/grep -v grep |  /usr/bin/grep +S `;
    @Ot = `/usr/bin/ps -uwx | /usr/bin/grep OperatorTool | /usr/bin/grep -v grep `;
    @Obj = `/usr/bin/ps -uwx | /usr/bin/grep EV_ObjectManager | /usr/bin/grep -v grep | /usr/bin/grep -v Helper`;
    $string = $Ev[0];
    @str = split( ' ' , $string );
    $state  = $str[7];
    if ( "$state" eq "IW" )
    {
	$busy--;
    }    
    $string = $Ot[0];
    @str = split( ' ' , $string );
    $state  = $str[7];
    if ( "$state" eq "IW" )
    {
	$busy--;
    }    
    $string = $Obj[0];
    if ( "$string" eq "" )
    {
	$busy--;
    }    
}


    
