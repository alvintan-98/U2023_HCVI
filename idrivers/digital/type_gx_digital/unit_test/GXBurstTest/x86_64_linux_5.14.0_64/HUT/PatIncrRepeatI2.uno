Unison:U1.0:S4.1;
Pattern Pat0 {
Type Logic;
PinList = "DIG1Pins"; 
SubsetPins testPins = "P048+P050+P052";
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



$PatIncrAliasMap1
*000* t_WFTRef, testPins; <RPT 3300000>
*011* t_WFTRef, testPins; <RPT 8300000>
*011* t_WFTRef, testPins;
*011* t_WFTRef, testPins;
*001* t_WFTRef, testPins; <RPT 3400000>
*001* t_WFTRef, testPins; 
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins; <RPT 1500000>
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins; <RPT 3300000>
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins; 
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins; <RPT 2300000>
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins; <RPT 8300000>
*001* t_WFTRef, testPins;
*001* t_WFTRef, testPins;
}


