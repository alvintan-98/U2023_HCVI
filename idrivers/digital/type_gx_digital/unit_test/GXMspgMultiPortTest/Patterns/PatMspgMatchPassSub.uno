Unison:U1.0:S4.1;
Pattern mspg10 {
Type USeq;
PinList = "AllPins"; 
PinUsage "AllPins" = GX;
AliasMap LTXC_MSDMap; 
Default WaveformTable T0;



USeqPins Port1 = "Port1";


/*               -------- -------- --*/
/*               PPPPPPPP PPPPPPPP PP*/
/*               00000000 00000000 00*/
/*               00000111 00000111 11*/
/*               02468024 13579135 67*/
/*               -------- -------- --*/
Default Vector * 11001100 XXXXXXXX XX *;


/* -- ----*/
/* PP PPPP*/
/* 00 0000*/
/* 00 0000*/
/* 46 1357*/
/* -- ----*/
   
$MspgSub1 
 * 11 HHHH* Port1; <USEQ 100> 
 * 11 HHHH* Port1; <FAIL_SEQF>  "Redirect fails for sequential MATCH"
 * 11 HHHH* Port1;  
 * 11 HHHH* Port1; <SELECT 0>
 * 11 HHHH* Port1; 
 * 11 HHHH* Port1; <RPT 224>  "<RPT DspPipeline>"
 * 11 HHHH* Port1; 
 * 11 HHHH* Port1; 
 
 * 11 HHHH* Port1; <CLOOPA 24>
 * 11 HHHH* Port1; 
 * 11 HHHH* Port1; <RESETFLAG (SEQF)>
 * 11 HHHH* Port1; 
 * 11 HHHH* Port1;  
 * 11 HHHH* Port1;  
 * 11 HHHH* Port1; 
 * 11 HHHH* Port1; <RPT 91> "<RPT MatchPipeline>"

 * 11 HHHH* Port1;  
 * 11 HHHH* Port1;  <CENDLOOPA SEQF>
 * 11 HHHH* Port1;  
 * 11 HHHH* Port1;  
 * 11 HHHH* Port1;  <USEQ_FAIL>
 * 11 HHHH* Port1;  
 * 11 HHHH* Port1;  
 * 11 HHHH* Port1;  

 * 11 HHHH* Port1;  <FAIL_ON>  "Redirect fails for functional fail"
 * 11 HHHH* Port1;  
 * 11 HHHH* Port1;  
 * 11 HHHH* Port1;  
 * 11 HHHH* Port1;  
 * 11 HHHH* Port1;  
 * 11 HHHH* Port1;  
 * 11 HHHH* Port1;  <USEQ_END>

}
