Unison:U1.0:S4.1;
Pattern Pat0 {
Type Logic;

PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap IncrAliasMap;
SubsetPins testPins = "P0000+P0001+P0002";
Default WaveformTable t_WFTRef;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;


$PatIncrAliasMap2
*100* t_WFTRef, testPins;
*111* t_WFTRef, testPins;
*111* t_WFTRef, testPins;
*111* t_WFTRef, testPins;
*101* t_WFTRef, testPins;
*101* t_WFTRef, testPins;
*101* t_WFTRef, testPins;
*101* t_WFTRef, testPins;
*101* t_WFTRef, testPins;
*101* t_WFTRef, testPins;
*1V1* t_WFTRef, testPins;
*1P1* t_WFTRef, testPins;
*101* t_WFTRef, testPins;
*111* t_WFTRef, testPins;
*111* t_WFTRef, testPins;
*101* t_WFTRef, testPins;
}

