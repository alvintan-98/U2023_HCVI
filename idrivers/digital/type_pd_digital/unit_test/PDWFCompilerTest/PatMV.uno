Unison:SyntaxRevision1709.1;
Pattern PatMV {
Comment = "";
Type Logic;

PinList = "AllPins";
PinUsage "AllDrivePins" = PD;
PinUsage "AllComparePins" = PD;
AliasMap InputMap2;
AliasMap InputMap2 = "AllDrivePins";
AliasMap OutputMap2 = "AllComparePins";

Default WaveformTable WFT2;

$MV_Start  
*0000000000 LLLLLLLLLL* WFT2; 
*0000000000 LLLLLLLLLL* WFT2; 
*0000000000 LLLLLLLLLL* WFT2;
*MMMMMVVVVV MMMMMVVVVV* WFT2; "Test for MidBand/Valid"
*1111111111 HHHHHHHHHH* WFT2;
*1111111111 HHHHHHHHHH* WFT2;
*1111111111 HHHHHHHHHH* WFT2; 
*MMMMMVVVVV MMMMMVVVVV* WFT2; "Test for MidBand/Valid"
*0000000000 LLLLLLLLLL* WFT2; 
$MV_Stop  
*XXXXXXXXXX XXXXXXXXXX* WFT2;
}
