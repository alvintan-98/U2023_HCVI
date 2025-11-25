Unison:U1.0:S4.1;
Pattern Pat0 {
Type Logic;
PinList = "DIG1Pins"; 
SubsetPins testPins = "P048+P050+P053";
PinUsage "DIG1Pins" = GX;
AliasMap IncrAliasMap;
Default WaveformTable t_WFTRef;

/*   InPins1      OutPins1     InPins2      OutPins2     BidPins    Clks */
/* ------------ ------------ ------------ ------------ ------------ ---- */
/* PPPPPPPPPPPP PPPPPPPPPPPP PPPPPPPPPPPP PPPPPPPPPPPP PPPPPPPPPPPP PPPP */
/* 000000000000 000000000000 000000000000 000000000000 000000000000 0000 */
/* 000001111122 000001111122 222333334444 222333334444 455555455555 6666 */
/* 024680246802 135791357913 468024680246 579135791357 802468913579 0123 */
Default Vector
  *000000000000 XXXXXXXXXXXX 000000000000 XXXXXXXXXXXX XXXXXXXXXXXX 0000*; 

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

