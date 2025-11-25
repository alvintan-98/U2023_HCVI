Unison:U1.0:S4.1;
Pattern MainMspgSeg12Pat_SPR167751 {
Type Logic;
PinList = "First8Pins";
PinUsage  "First8Pins" = GX;
AliasMap LTXC_DigMap; 
Default WaveformTable T0;       						
/* ------------ ------------ ------------ ------------ ------------ ---- */
/* PPPP PPPP */
/* 0000 0000 */
/* 0000 0000 */
/* 0246 1357 */
$MainSeg12Pat_SPR167751
  *0000 LLLL*;
  *0001 LLLH*;
  *0010 LLHL*;
  *0100 LHLL*;
  *1000 HLLL*;
  *0100 LHLL*;
  *0010 LLHL*;
  *0001 LLLH*;

  *1111 HHHH*; <JSR MspgSub>
  *1111 HHHH*; <CLOOPA 100, USEQ_WAIT>
  *1111 HHHH*;
  *1111 HHHH*; <COND USBF>  
  *1111 HHHH*; <RPT 94>
  *1111 HHHH*;
  *1111 HHHH*; 
  *1111 HHHH*; <CENDLOOPA USBF>

  *1111 HHHH*; 
  *1111 HHHH*;
  *1111 HHHH*;
  *1111 HHHH*; 
  *1111 HHHH*;
  *1111 HHHH*;
  *1111 HHHH*; 
  *1111 HHHH*; <STOP_IDLE>
}
