#!/usr/bin/perl

use IO::File;
use Cwd;
use Class::Struct;
use Switch;

#>>new functions
#@skipRegList = false;

sub skipReg
{
    my $skipFileName = @_[ 0 ];
    my $regName = @_[ 1 ];
    $isFound = 0;
    
    #print "skipReg: $skipFileName, $regName\n";
    
    if( !$skipFileName )
    {
        #print "Skip because the file is not specified: $skipFileName\n";
        return $isFound;
    }  
     
    #open file   
    if( false == open( skipFileHandle, $skipFileName ) )
    {
       print "ERROR: Failed to open $skipFileName file\n";
       die $!;	
    }
    
    #search string in open file
    $isFound = grep{/$regName/} <skipFileHandle>;
    #print "isFound=$isFound\n";
    
    #clode file
    close skipFileHandle;    
    
    #return search result
    return $isFound;
}

struct RegInfo =>
{
    name => '$',
    frmt => '$'
};

@G_regInfoList;
sub fillRegInfoList
{
    if( -1 == $#G_regInfoList )
    {
        my $testerName = @_[0];
        my $boardName = @_[1];
        my $skipFileName = @_[2];

        $regManualFilePath = "/vobs/src/rdbu/reg_manual/$testerName\_reg_manual.text";
        $boardNameDesc = "Board: ".$boardName;
        
        #>>Open play-script file        
        if( fale == open( REG_MANUAL_FILE_HNDL, "< $regManualFilePath" ) )
	{
		print "ERROR: Failed to open $regManualFilePath file\n";
		die $!;
	}
        #<<
        
        $isBoardRegDescStarted = 0;
        $skipCurrentLine = 1;
        while ( <REG_MANUAL_FILE_HNDL> )
        {
            if( 1 == $isBoardRegDescStarted )
            {       
                if( $_ =~ /Notes\:/ || $_ =~ /Title\:/ )
                {                       
                    last;
                }   
                
                #find only register description lines
                if( $_ =~ /FMT000/
                    || $_ =~ /FMT001/
                    || $_ =~ /FMT004/
                    || $_ =~ /FMT008/
                    || $_ =~ /FMT016/
                    || $_ =~ /FMT032/
                    || $_ =~ /FMT064/
                    || $_ =~ /FMT128/
                    || $_ =~ /FMT256/
                    || $_ =~ /SWF000/
                    || $_ =~ /SWF001/
                    || $_ =~ /SWF004/
                    || $_ =~ /SWF008/           
                    || $_ =~ /SWF016/
                    || $_ =~ /SWF032/
                    || $_ =~ /SWF064/
                    || $_ =~ /SWF128/
                    || $_ =~ /SWF256/
                    || $_ =~ /TPA/
                    || $_ =~ /SWT/
                    || $_ =~ /FMTA32/
                    || $_ =~ /SWFA32/
                )
                {
                    #print $_;
                    
                    @columns = split(/ /);
                    
                    $validColumnNum = 0;
                    $regName = "";
                    $regFormat = "";
                    for( $c = 0; $c <= $#columns && $validColumnNum != 2; $c++ )
                    {
                        if( $columns[ $c ] )
                        {
                            $validColumnNum++;              
                            
                            if( 1 == $validColumnNum )
                            {
                                $regName = $columns[ $c ];
                            }
                            else
                            {   
                                #>>debugging
                                #print "$columns[ $c ] \n";
                                #<<
                                
                                @formatArgs = split( '-', $columns[ $c ] );
                                #>>debugging
                                #print "First arg = $formatArgs[ 0 ], Second arg = $formatArgs[ 1 ] \n";
                                #<<
                                
                                $firstArgLength = length( $formatArgs[ 0 ] );
                                if( 3 < $firstArgLength )
                                {
                                    $regFormat = substr $formatArgs[ 0 ], 3, $firstArgLength - 3;
                                }
                            }                   
                        }
                    }
                    
                    $isSkip = skipReg( $skipFileName, $regName );                  
                    if( $isSkip )
                    {
                        #print "Skipped $regName\n";                        
                        next;
                    }
        #>>debugging
        #print "regName = $regName, regFormat = $regFormat \n";
        #<<         
        
                    my $regInfo = RegInfo->new();
                    $regInfo->name( $regName );
                    $regInfo->frmt( $regFormat );
                    
                    push( @G_regInfoList, $regInfo );
                    #$perRegScriptCmd = sprintf( "/usr/bin/perl ./hsio_create_HWT_perregister_script.pl $regName $regFormat $G_regScriptsPath" );
        #>>debugging
        #print "Going to execute: $perRegScriptCmd";
        #<<                         
        
                    #system( $perRegScriptCmd );
        #>>debugging
        #last;
        #<<
                }
            }
            else
            {
                if($_ =~ /$boardNameDesc/)
                {
                    $isBoardRegDescStarted = 1;
                }
            }
        }
        
        #>>close file
        close( REG_MANUAL_FILE_HNDL );
        #<<     
    }   
}

sub getRegInfoList
{   
    if( -1 == $#G_regInfoList )
    {
        my $testerName = @_[0];
        my $boardName = @_[1];
        my $skipFileName = @_[2];

	if( "" eq $skipFileName )
	{
		print "Going to generate playscript for all $boardName registers\n"
	}
        
        fillRegInfoList( $testerName, $boardName, $skipFileName );
    }
    
    return @G_regInfoList;  
}

#>>Create register r commands
sub createReadCommands
{
    my $regName = @_[ 0 ];
    my $regFormat = @_[ 1 ];
    my $chStart = @_[ 2 ];
    my $chEnd = @_[ 3 ];     
    my $isDebugging = @_[ 4 ];  

    
    if( $isDebugging )
    {   
        printf("#>>reg=%s, fmt=%s, chStart=%s, chEnd=%s\n", $regName, $regFormat, $chStart, $chEnd );
    }
            
    #>>Test r/w by channels only 
    for(    $currChannel = $chStart; 
            $currChannel <= $chEnd; 
            $currChannel += $regFormat
    )
    {                           
        #>>read by channel
        $currCmd = sprintf( "r %s.%d\n",
                        $regName, 
                        $currChannel
                    );
        #<<
                    
        print $REG_OUT_FILE_HNDL $currCmd;    
    }
    #<<Test r by channels only
}
#<<Create register r/ commands
  
#>>main script body      
#$isDebugging = false;

$size = @ARGV;
if( 0 == $size || "-help" eq $ARGV[ 0 ] )
{
	print "\n";
	print "Usage: genReadAllRegsHWT.pl slotNumber [skipRegFile]\n";
	print "       where \n";
	print "             slotNumber: a valid HSIO slot number from [13, 21, 45, 53, 77, 85, 109, 117] set\n"; 
	print "             skipRegFile: optional, file with register list to skip\n";
	print "\n";	
	exit;
}

my $slotNum = $ARGV[ 0 ];    #slot number
my $skipFile = $ARGV[ 1 ];    #skip file path
my $chStart;
my $chEnd;

switch( $slotNum )
{
case 13
    {
        $chStart = 0;
        $chEnd = 31;         
    }
case 21
    {
        $chStart = 32;
        $chEnd = 63;  
    }   
case 45
    {
        $chStart = 64;
        $chEnd = 95;  
    }  
case 53
    {
        $chStart = 96;
        $chEnd = 127;  
    }  
case 77
    {
        $chStart = 128;
        $chEnd = 159;  
    }  
case 85
    {
        $chStart = 160;
        $chEnd = 191;  
    }  
case 109
    {
        $chStart = 192;
        $chEnd = 223;  
    }   
case 117
    {
        $chStart = 224;
        $chEnd = 255;  
    }  
else
    {
        print "ERROR: Invalid slot number: $slotNum\n";
        exit;
    }                                                        
}

@regInfoList = getRegInfoList( "FX1", "HSIO", $skipFile );





    
    
#>>format play-script file name for register
$regFileName = sprintf( "read%sRegsHWT_ch%s_ch%s.plscr"
		, ( "" eq $skipFile ? "All" : "" )
		, $chStart
		, $chEnd             
        );

unlink( $regFileName ); 
    
#>>Open play-script file
open $REG_OUT_FILE_HNDL, "> $regFileName"  or die $!;
#<<
    
foreach $regInfo ( @regInfoList )
{
    $regName = $regInfo->name;
    $regFormat = $regInfo->frmt;
    
    if( $isDebugging )
    {
        print "regName = $regName, regFormat = $regFormat\n";
    }

    createReadCommands( 
        $regName
        , $regFormat
        , $chStart
        , $chEnd
        , $isDebugging 
    );
}

#>>close file
close( $REG_OUT_FILE_HNDL );
#<<

print "Done. The $regFileName is generated in current directory\n";

#<<main script body


