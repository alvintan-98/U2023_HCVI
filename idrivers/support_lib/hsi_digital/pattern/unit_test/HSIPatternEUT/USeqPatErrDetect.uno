Unison:U1.0:S4.1;
Pattern SimplePatA {
Type USeq;
PinList = "AllPins"; 
PinUsage "InPins" = HSI;
PinUsage "OutPins" = GX;
USeqPins mspgPins = "AllPins";

AliasMap LTXC_MSDMap; 
Default WaveformTable T0;
Default Vector *00000000 XXXXXXXX*;

/*          PPPPPPPP  */
/* TTTTTTTT 00000000  */
/* 11223344 00000000  */
/* npnpnpnp 01234567  */



  *10000000 HLLLLLLL* mspgPins ; <USEQ 20> //  00
  *01000000 LHLLLLLL* mspgPins ;
  *00100000 LLHLLLLL* mspgPins ;
  *00010001 LLLHLLLL* mspgPins ;
  *00001000 LLLLHLLL* mspgPins ;
  *00000100 LLLLLHLL* mspgPins ;
  *00000010 LLLLLLHL* mspgPins ; <rpt 50>
  *00000000 LLLLLLLH* mspgPins ;
  *00000010 LLLLLLHL* mspgPins ; <rpt 43>
  *00000100 LLLLLHLL* mspgPins ;
  *00001000 LLLLHLLL* mspgPins ;
  *00010001 LLLHLLLL* mspgPins ;
  *00100000 LLHLLLLL* mspgPins ; <rpt 1220>
  *11000000 HHLLLLLL* mspgPins ;
  *01111111 LHHHHHHH* mspgPins ; <rpt 210>
  *11000000 HHLLLLLL* mspgPins ;
  *00001010 LLLLHLHH* mspgPins ;
  *00001100 LLLLHHLL* mspgPins ;
  *00001100 LLLLHHLH* mspgPins ;
  *11111011 HHHHHLHH* mspgPins ;
  *11111101 HHHHHHLH* mspgPins ;
  *11111111 HHHHHHHL* mspgPins ;
  *11111101 HHHHHHLH* mspgPins ;
  *11111011 HHHHHLHH* mspgPins ;
  *11110111 HHHHLHHH* mspgPins ;
  *11101110 HHHLHHHH* mspgPins ;
  *11110111 HHHHLHHH* mspgPins ;<USEQ_END>
}














