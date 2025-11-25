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
 * 111 XXX * Port3; <USEQ 100> 
 * 111 XXX * Port3; 
 * 111 XXX * Port3;  
 * 111 XXX * Port3; <SELECT 0>
 * 111 XXX * Port3; 
 * 111 XXX * Port3; <RPT 224> 
 * 111 XXX * Port3; 
 * 111 XXX * Port3;
   
 * 111 XXX * Port3;  
 * H11 LXX * Port3; "Fail"
 * XXX XXX * Port3;  
 * XXX XXX * Port3; 
 * 111 XXX * Port3; <RPT 91>
 * 111 XXX * Port3; 
 * 111 XXX * Port3; <FAIL_SEQF> 
 * 111 XXX * Port3;  
  
 * 111 XXX * Port3; <CLOOPA 24>
 * 111 XXX * Port3; 
 * 111 XXX * Port3; <RESETFLAG (SEQF)>
 * 111 XXX * Port3;
 * WWW RRR * Port3; <NEXT DspRef3, NEXT RegRef3>
 * 111 XXX * Port3;  
 * 111 XXX * Port3; 
 * 111 XXX * Port3;  <RPT 91>
   
 * 111 XXX * Port3;  
 * 111 XXX * Port3;  <CENDLOOPA SEQF>
 * 111 XXX * Port3;  
 * 111 XXX * Port3; <FAIL_ON> 
 * HHX LXX * Port3; "Fail"
 * 111 XXX * Port3;   
 * 111 XXX * Port3;   
 * 111 XXX * Port3; <USEQ_FAIL>
   
 * 111 XXX * Port3;  
 * 111 XXX * Port3;  
 * 111 XXX * Port3;  
 * 111 XXX * Port3; 
 * HHX LLX * Port3; "Fail"
 * 111 XXX * Port3;  
 * 111 XXX * Port3;  
 * 111 XXX * Port3;  <USEQ_END>
 
 $MspgSub2 
 * 111 XXX * Port4; <USEQ 100> 
 * 111 XXX * Port4; 
 * 111 XXX * Port4;  
 * 111 XXX * Port4; <SELECT 0>
 * 111 XXX * Port4; 
 * 111 XXX * Port4; <RPT 224> 
 * 111 XXX * Port4; 
 * 111 XXX * Port4;
                 
 * 111 XXX * Port4;  
 * H11 LXX * Port4; "Fail"
 * 111 XXX * Port4;  
 * 111 XXX * Port4; 
 * 111 XXX * Port4; <RPT 91>
 * 111 XXX * Port4; 
 * 111 XXX * Port4; <FAIL_SEQF> 
 * 111 XXX * Port4;  
                 
 * 111 XXX * Port4; <CLOOPA 24>
 * 111 XXX * Port4; 
 * 111 XXX * Port4; <RESETFLAG (SEQF)>
 * 111 XXX * Port4;
 * WWW RRR * Port4; <NEXT DspRef4, NEXT RegRef4>
 * 111 XXX * Port4;  
 * 111 XXX * Port4; 
 * 111 XXX * Port4;  <RPT 91>
                 
 * 111 XXX * Port4;  
 * 111 XXX * Port4;  <CENDLOOPA SEQF>
 * 111 XXX * Port4;  
 * 111 XXX * Port4; <FAIL_ON> 
 * HHX LXX * Port4; "Fail"
 * 111 XXX * Port4;   
 * 111 XXX * Port4;  
 * 111 XXX * Port4; <USEQ_FAIL>
                 
 * 111 XXX * Port4;  
 * 111 XXX * Port4;  
 * 111 XXX * Port4; 
 * HHX LLX * Port4; "Fail"
 * 111 XXX * Port4; 
 * 111 XXX * Port4;  
 * 111 XXX * Port4;  
 * 111 XXX * Port4;  <USEQ_END>
}
