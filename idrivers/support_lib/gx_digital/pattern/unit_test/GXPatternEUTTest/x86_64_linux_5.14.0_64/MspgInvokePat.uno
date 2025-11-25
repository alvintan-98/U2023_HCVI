
Unison:U1.0c:S5.3;
Pattern MspgInvokePat {
Comment = "This is multi-line object comments added to the pattern.
This is where we need to describe OLD and NEW syntax.
";

Type Logic;
PinList = "AllPinsMspg";
PinUsage "AllPinsMspg" = GX;
AliasMap LTXC_MSDMap;
Default WaveformTable T0;
Default Vector *XXXXXXXX XXXXXXXX*;

/*   PPPPPPPPP PPPPPPPP */
/*   000000000 00000000 */
/*   000000004 44555555 */
/*   012345677 89012345 */

$MyPat1
    *XXXXXXXX XXXXXXXX*; <RPT 100000>
    *XXXXXXXX XXXXXXXX*;
    *11111111 00000000*; <JSR MSMatch1>    
    *10111011 00000000*; <CLoopA 2000, USEQ_WAIT>
    *10111011 00000000*; < RPT 200>
    *10111011 00000000*; 
    *10111011 00000000*; 
    *10111011 00000000*; <CEndLoopA USBF>
    *HLHHHLHH LLLLLLLL*; <RPT 9>
    *10111011 00000000*;
    *LHHLLHHL LLLLLLLL*; <JSR MSMatch2>
    *10111011 00000000*; <CLoopA 2000, USEQ_WAIT>
    *10111011 00000000*; < RPT 200>
    *10111011 00000000*; 
    *10111011 00000000*; 
    *10111011 00000000*; <CEndLoopA USBF>
    *10111011 00000000*; 
    *10111011 00000000*; <JSRI>
    *10111011 00000000*; 
$Last  
    *10111011 00000000*; <RPT 16>
    *LHHLLHHL LLLLLLLL*;
    *01100110 00000000*;
    *HLLHHLLH LLLLLLLL*;
}



