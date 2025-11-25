Unison:U1.0:S4.1;
Pattern SubMspgSeg12Pat_SPR167751 {
Type USeq;
PinList = "First8Pins";
PinUsage  "First8Pins" = GX;
AliasMap LTXC_DigMap; 
Default WaveformTable T0;       						
USeqPins mspgPins = "First8Pins";

/* --------- */
/* PPPP PPPP */
/* 0000 0000 */
/* 0000 0000 */
/* 0246 1357 */
$MspgSub
  *0000 LLLL* mspgPins; <USEQ 200>
  *0000 LLLL* mspgPins;
  *0000 LLLL* mspgPins;
  *0000 LLLL* mspgPins;
  *0000 LLLL* mspgPins;
  *0000 LLLL* mspgPins;
  *0000 LLLL* mspgPins;
  *0000 LLLL* mspgPins; 

  *0000 LLLL* mspgPins; 
  *0000 LLLL* mspgPins; 
  *0000 LLLL* mspgPins; 
  *0000 LLLL* mspgPins; 
  *0000 LLLL* mspgPins; 
  *1010 HLHL* mspgPins; 
  *0000 LLLL* mspgPins;
  *0000 LLLL* mspgPins;

  *0000 LLLL* mspgPins; 
  *0000 LLLL* mspgPins; 
  *0000 LLLL* mspgPins;
  *0000 LLLL* mspgPins;
  *0000 LLLL* mspgPins; 
  *0000 LLLL* mspgPins;
  *0000 LLLL* mspgPins; 
  *0000 LLLL* mspgPins; <USEQ_END>   
}
