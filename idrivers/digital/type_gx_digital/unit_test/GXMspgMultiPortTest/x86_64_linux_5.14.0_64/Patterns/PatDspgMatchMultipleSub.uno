Unison:U1.0:S4.1;
Pattern mspg19 {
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

/*               -------- -------- -- */
/*               PPPPPPPP PPPPPPPP PP */
/*               00000000 00000000 00 */
/*               00000111 00000111 11 */
/*               02468024 13579135 67 */
/*               -------- -------- -- */
Default Vector * XXXXXXXX XXXXXXXX XX *;


/* -- ----*/
/* PPP PPP*/
/* 000 000*/
/* 000 000*/
/* 246 357*/
/* -- ----*/
   
$MspgSub1 
 * 111 HHH * Port3; <USEQ 400> 
 * 111 HHH * Port3; <FAIL_SEQF>  "Redirect fails for sequential MATCH"
 * 111 HHH * Port3;  
 * 111 HHH * Port3; <SELECT 0>
 * 111 HHH * Port3; 
 * 111 HHH * Port3; <RPT 224> 
 * 111 HHH * Port3; 
 * 111 HHH * Port3; <RPT 170> "This ensures for the passing following match loop starts at modulo 400 count"
     
 * 111 HHH * Port3; <CLOOPA 6>
 * 111 HHH * Port3; <RPT 297> "This ensures the match loop is 400 per iteration"
 * 111 HHH * Port3; <RESETFLAG (SEQF)>
 * 111 HHH * Port3; 
 * SSS WWW * Port3; <NEXT DspRef3, NEXT RegRef3> 
 * 111 HHH * Port3;  
 * 111 HHH * Port3; 
 * 111 HHH * Port3; <RPT MatchPipeline>
 
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  <CENDLOOPA SEQF>
 * 111 HHH * Port3;  <RPT 386> "This ensures once outside the match loop, till the end of MSPG another 400 cycles are used"
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  
     
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  <USEQ_FAIL>
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  <FAIL_ON> 
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  <USEQ_END>

/* -------- --------*/   
$MspgSub2
 * 111 HHH * Port3; <USEQ 400> 
 * 111 HHH * Port3; <FAIL_SEQF>  "Redirect fails for sequential MATCH"
 * 111 HHH * Port3;  
 * 111 HHH * Port3; <SELECT 1>
 * 111 HHH * Port3; 
 * 111 HHH * Port3; <RPT 224> 
 * 111 HHH * Port3; 
 * 111 HHH * Port3; <RPT 170> "This ensures for the passing following match loop starts at modulo 400 count"
     
 * 111 HHH * Port3; <CLOOPA 6>
 * 111 HHH * Port3; <RPT 297> "This ensures the match loop is 400 per iteration"
 * 111 HHH * Port3; <RESETFLAG (SEQF)>
 * 111 HHH * Port3; 
 * SSS KKK * Port3; <NEXT DspRef3, NEXT RegRef3>
 * 111 HHH * Port3;  
 * 111 HHH * Port3; 
 * 111 HHH * Port3; <RPT MatchPipeline>
     
     
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  <CENDLOOPA SEQF>
 * 111 HHH * Port3;  <RPT 386> "This ensures once outside the match loop, till the end of MSPG another 400 cycles are used"
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  
     
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  <USEQ_FAIL>
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  <FAIL_ON>
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  
 * 111 HHH * Port3;  <USEQ_END>


/* -- ----*/
/* PPP PPP*/
/* 000 000*/
/* 111 111*/
/* 024 135*/
/* -- ----*/


$MspgSub3 
 * 111 HHH * Port4; <USEQ 400> 
 * 111 HHH * Port4; <FAIL_SEQF>  "Redirect fails for sequential MATCH"
 * 111 HHH * Port4;  
 * 111 HHH * Port4; <SELECT 0>
 * 111 HHH * Port4; 
 * 111 HHH * Port4; <RPT 224> 
 * 111 HHH * Port4; 
 * 111 HHH * Port4; <RPT 170> "This ensures for the passing following match loop starts at modulo 400 count"
 
 * 111 HHH * Port4; <CLOOPA 6>
 * 111 HHH * Port4; <RPT 297> "This ensures the match loop is 400 per iteration"
 * 111 HHH * Port4; <RESETFLAG (SEQF)>
 * 111 HHH * Port4; 
 * SSS KKK * Port4; <NEXT DspRef4, NEXT RegRef4> 
 * 111 HHH * Port4;  
 * 111 HHH * Port4; 
 * 111 HHH * Port4; <RPT MatchPipeline>
 

 * 111 HHH * Port4;  
 * 111 HHH * Port4;  <CENDLOOPA SEQF>
 * 111 HHH * Port4;  <RPT 386> "This ensures once outside the match loop, till the end of MSPG another 400 cycles are used"
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  

 * 111 HHH * Port4;  
 * 111 HHH * Port4;  <USEQ_FAIL>
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  <FAIL_ON>
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  <USEQ_END>

/* -------- --------*/   
$MspgSub4
 * 111 HHH * Port4; <USEQ 400> 
 * 111 HHH * Port4; <FAIL_SEQF>  "Redirect fails for sequential MATCH"
 * 111 HHH * Port4;  
 * 111 HHH * Port4; <SELECT 1>
 * 111 HHH * Port4; 
 * 111 HHH * Port4; <RPT 224> 
 * 111 HHH * Port4; 
 * 111 HHH * Port4; <RPT 170> "This ensures for the passing following match loop starts at modulo 400 count"

 * 111 HHH * Port4; <CLOOPA 6>
 * 111 HHH * Port4; <RPT 297> "This ensures the match loop is 400 per iteration"
 * 111 HHH * Port4; <RESETFLAG (SEQF)>
 * 111 HHH * Port4; 
 * SSS KKK * Port4; <NEXT DspRef4, NEXT RegRef4>
 * 111 HHH * Port4;  
 * 111 HHH * Port4; 
 * 111 HHH * Port4; <RPT MatchPipeline>
 

 * 111 HHH * Port4;  
 * 111 HHH * Port4;  <CENDLOOPA SEQF>
 * 111 HHH * Port4;  <RPT 386> "This ensures once outside the match loop, till the end of MSPG another 400 cycles are used"
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  
          
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  <USEQ_FAIL>
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  <FAIL_ON>
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  
 * 111 HHH * Port4;  <USEQ_END>
}
