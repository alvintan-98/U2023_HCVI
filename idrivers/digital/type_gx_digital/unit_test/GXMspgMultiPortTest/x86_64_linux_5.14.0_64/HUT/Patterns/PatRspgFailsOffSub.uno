Unison:U1.0:S4.1;
Pattern mspg24 {
Type USeq;
PinList = "AllPins"; 
PinUsage "AllPins" = GX;
AliasMap LTXC_MSDMap; 
Default WaveformTable T0;

SendRef DspRef3 = "Port3";
RegSendRef RegRef3 = "Port3";
SendRef DspRef4 = "Port4";
RegSendRef RegRef4 = "Port4";

USeqPins Port3 = "Port3";
USeqPins Port4 = "Port4";

/*               -------- -------- --*/
/*               PPPPPPPP PPPPPPPP PP*/
/*               00000000 00000000 00*/
/*               00000111 00000111 11*/
/*               02468024 13579135 67*/
/*               -------- -------- --*/
Default Vector * 11001100 XXXXXXXX XX *;


/* -- ----*/
/* PPP PPP*/
/* 000 000*/
/* 000 000*/
/* 246 357*/
/* --- ---*/
   
$MspgSub1 
 * 111 HHH  * Port3; <USEQ 100> 
 * 111 HHH  * Port3; 
 * 111 HHH  * Port3;  
 * 111 HHH  * Port3; <SELECT 0>
 * 111 HHH  * Port3; 
 * 111 HHH  * Port3; <RPT 224> 
 * 111 HHH  * Port3; 
 * 111 HHH  * Port3;
 
 * 111 HHH  * Port3; <FAIL_OFF> 
 * LLL HHH  * Port3; "No Fail"
 * LLL HHH  * Port3; "No Fail" 
 * LLL HHH  * Port3; "No Fail"
 * 111 HHH  * Port3; 
 * 111 HHH  * Port3; <RPT 91>
 * 111 HHH  * Port3;  
 * 111 HHH  * Port3; <FAIL_SEQF> 
  
 * 111 HHH  * Port3; <CLOOPA 24>
 * 111 HHH  * Port3; 
 * 111 HHH  * Port3; <RESETFLAG (SEQF)>
 * 111 HHH  * Port3; 
 * WWW RRR  * Port3; <NEXT DspRef3, NEXT RegRef3> 
 * 111 HHH  * Port3;  
 * 111 HHH  * Port3; 
 * 111 HHH  * Port3; <RPT 91>
 
 * 111 HHH  * Port3;  
 * 111 HHH  * Port3;  <CENDLOOPA SEQF>
 * 111 HHH  * Port3;  
 * 111 HHH  * Port3; <FAIL_ON> 
 * HH1 L0H  * Port3; "Fail"
 * 111 HHH  * Port3;   
 * 111 HHH  * Port3;  
 * 111 HHH  * Port3;  <USEQ_FAIL>

 * 111 HHH  * Port3;  
 * 111 HHH  * Port3;  
 * 111 HHH  * Port3; 
 * HH1 LLH  * Port3; "Fail"
 * 111 HHH  * Port3; 
 * 111 HHH  * Port3;  
 * 111 HHH  * Port3;  
 * 111 HHH  * Port3;  <USEQ_END>
 
 $MspgSub2 
 * 111 HHH  * Port4; <USEQ 100> 
 * 111 HHH  * Port4; 
 * 111 HHH  * Port4;  
 * 111 HHH  * Port4; <SELECT 0>
 * 111 HHH  * Port4; 
 * 111 HHH  * Port4; <RPT 224> 
 * 111 HHH  * Port4; 
 * 111 HHH  * Port4;
 
 * 111 HHH  * Port4; <FAIL_OFF> 
 * 111 LLL  * Port4; "No Fail"
 * 111 LLL  * Port4; "No Fail" 
 * 111 LLL  * Port4; "No Fail"
 * 111 HHH  * Port4; 
 * 111 HHH  * Port4; <RPT 91>
 * 111 HHH  * Port4;  
 * 111 HHH  * Port4; <FAIL_SEQF> 
  
 * 111 HHH  * Port4; <CLOOPA 24>
 * 111 HHH  * Port4; 
 * 111 HHH  * Port4; <RESETFLAG (SEQF)>
 * 111 HHH  * Port4; 
 * WWW RRR  * Port4; <NEXT DspRef4, NEXT RegRef4> 
 * 111 HHH  * Port4;  
 * 111 HHH  * Port4; 
 * 111 HHH  * Port4; <RPT 91>
 
 * 111 HHH  * Port4;  
 * 111 HHH  * Port4;  <CENDLOOPA SEQF>
 * 111 HHH  * Port4;  
 * 111 HHH  * Port4; <FAIL_ON> 
 * HH1 L0H  * Port4; "Fail"
 * 111 HHH  * Port4;   
 * 111 HHH  * Port4;  
 * 111 HHH  * Port4;  <USEQ_FAIL>

 * 111 HHH  * Port4;  
 * 111 HHH  * Port4;  
 * 111 HHH  * Port4; 
 * HH1 LLH  * Port4; "Fail"
 * HHH 111  * Port4; 
 * 111 HHH  * Port4;  
 * 111 HHH  * Port4;  
 * 111 HHH  * Port4;  <USEQ_END>
}
