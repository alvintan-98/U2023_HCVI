Unison:U1.0:S4.1;
Pattern mspg12 {
Type USeq;
PinList = "AllPins"; 
PinUsage "AllPins" = GX;
AliasMap LTXC_MSDMap; 
Default WaveformTable T0;



USeqPins Port1 = "Port1";
USeqPins Port2 = "Port2";

/*               -------- -------- --*/
/*               PPPPPPPP PPPPPPPP PP*/
/*               00000000 00000000 00*/
/*               00000111 00000111 11*/
/*               02468024 13579135 67*/
/*               -------- -------- --*/
Default Vector * 11001100 XXXXXXXX XX *;

 
/* -------- -------- */
/* PP PPPP */
/* 00 0000 */
/* 00 0000 */
/* 46 1357 */
/* -------- ------ */
   
$MspgSub1
 * 11 HHHH * Port1;  <USEQ 100> 
 * 11 HHHH * Port1; 
 * 11 HHHH * Port1; 
 * 11 HHHH * Port1; 
 * 11 HHHH * Port1; 
 * 11 HHHH * Port1; 
 * 11 HHHH * Port1; 
 * 11 HHHH * Port1;  <USEQ_END>

/* -------- -------- */
/* PP PPPP */
/* 00 0000 */
/* 11 0111 */
/* 24 9135 */
/* -------- ------ */
   
$MspgSub2
 * 11 HHHH * T2, Port2;  <USEQ 100> 
 * 11 HHHH * T2, Port2; 
 * 11 HHHH * T2, Port2; 
 * 11 HHHH * T2, Port2; 
 * 11 HHHH * T2, Port2; 
 * 11 HHHH * T2, Port2; 
 * 11 HHHH * T2, Port2; 
 * 11 HHHH * T2, Port2; <USEQ_END>
 
/* -------- -------- */   
}
