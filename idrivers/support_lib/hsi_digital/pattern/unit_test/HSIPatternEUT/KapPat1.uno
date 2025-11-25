Unison:U1.0:S4.1;
Pattern KapPat1 {
Type Kap;
PinList = "InPins"; 
PinUsage "InPins" = HSI;
AliasMap LTXC_MSDMap; 
Default WaveformTable TOKap;
Default Vector *00000000*;

/*           */
/* TTTTTTTT  */
/* 11223344  */
/* npnpnpnp  */



  *10000000 * TOKap; <rpt 128>
  *01000000 * TOKap; <rpt 128>
  *00100000 * TOKap; <rpt 128>
  *00010001 * TOKap; <rpt 128>
  *10000000 * TOKap; <rpt 128>
  *01000000 * TOKap; <rpt 128>
  *00100000 * TOKap; <rpt 128>
  *00010001 * TOKap; <rpt 128>
  *10000000 * TOKap; <rpt 128>
  *01000000 * TOKap; <rpt 128>
  *00100000 * TOKap; <rpt 128>
  *00010001 * TOKap; <rpt 128>
}














