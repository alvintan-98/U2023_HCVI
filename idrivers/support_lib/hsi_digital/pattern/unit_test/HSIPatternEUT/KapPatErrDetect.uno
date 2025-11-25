Unison:U1.0:S4.1;
Pattern KapPat1 {
Type Kap;
PinList = "AllPins"; 
PinUsage "InPins" = HSI;
PinUsage "OutPins" = GX;
AliasMap LTXC_MSDMap; 
Default WaveformTable TOKap;
Default Vector *00000000 XXXXXXXX*;

/*          PPPPPPPP  */
/* TTTTTTTT 00000000  */
/* 11223344 00000000  */
/* npnpnpnp 01234567  */



  *10000000 XXXXXXXX* TOKap; 
  *01000000 XXXXXXXX* TOKap; 
  *01000000 XXXXXXXX* TOKap; <rpt 509>
  *01000000 XXXXXXXX* TOKap; 
  *00100000 XXXXXXXX* TOKap; <LoopA 100>
  *00010001 XXXXXXXX* TOKap; <rpt 500>
  *10000000 XXXXXXXX* TOKap; 
  *01000000 XXXXXXXX* TOKap; 
  *00100000 XXXXXXXX* TOKap; <rpt 7>
  *00010001 XXXXXXXX* TOKap; 
  *10000000 XXXXXXXX* TOKap; <EndLoopA>
  *01000000 XXXXXXXX* TOKap; 
  *00100000 XXXXXXXX* TOKap; <rpt 510>
  *00010001 XXXXXXXX* TOKap; 
}














