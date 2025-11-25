Unison:U1.0:S4.1;
Pattern Pat0 {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap IncrAliasMap;
SubsetPins testPins = "P0000+P0001+P0002";
Default WaveformTable t_WFTRef;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;

$PatIncrAliasMap1
*000* t_WFTRef, testPins;
*011* t_WFTRef, testPins;
*011* t_WFTRef, testPins;
*011* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
*0L1* t_WFTRef, testPins;
*0P0* t_WFTRef, testPins;
*011* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
}


