Unison:SyntaxRevision1709.1;
Pattern Pat3 {
Comment = "";
Type Logic;

PinList = "AllPins";
PinUsage "AllPins" = PD;
AliasMap CustomMap;

Default WaveformTable W0;

$MV_Start
*LLLLLLLL LLLLLLLL*;
*LLLLLLLL LLLLLLLL*;
*LLLLLLLL LLLLLLLL*;
*MMMMVVVV MMMMVVVV*;  "Test for MidBand/Valid"
*HHHHHHHH HHHHHHHH*;
*HHHHHHHH HHHHHHHH*;
*HHHHHHHH HHHHHHHH*;
*MMMMVVVV MMMMVVVV*;  "Test for MidBand/Valid"
*LLLLLLLL LLLLLLLL*;
$MV_Stop  
*XXXXXXXX XXXXXXXX*;
}
