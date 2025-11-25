Unison:U1.0:S4.1;
Pattern MspgPatMinVecCheck_ErrDetect {
Type USeq;
PinList = "AllPinsMspg"; 
PinUsage "AllPinsMspg" = GX;
AliasMap LTXC_MSDMap; 
Default WaveformTable T0;
Default Vector *XXXXXXXXXXXXXXXX*;
SendRef SRef1 = "PG1";
SendRef SRef2 = "P073+P074+P072";
SendRef SRef3 = "AllInsDR";
SendRef SRef4 = "AllInsDR +P000";

USeqPins mspgPins = "AllInsDR";
USeqPins mspgPins2 = "AllOutsDR";
/* PPPPPPPPPPPPPPPP PPPPPPPPPPPPPPPP PPPPPPPPPPPPPPPP PPPPPPPPPPPPPPPP */
/* 0000000000000000 0000000000000000 0000000000000000 0000000000000000 */
/* 0000000000111111 1111222222222233 3333333344444444 4455555555556666 */
/* 0123456789012345 6789012345678901 2345678901234567 8901234567890123 */
$MSPatch1
$MSPatchX
  *XXXXXXXX* T0, mspgPins; <USEQ 100>               "start of uSequencer 1"
  *11111111* T0, mspgPins; <SELECT 0>           "1st packet"
  *HLHHHLHH* T0, mspgPins; <RPT SendPipeline>
  *10111011* T0, mspgPins; <RPT 266>            "output next packet from DSP send"
  *LHHLLHHL* T0, mspgPins; <CLOOPA 600>
  *01100110* T0, mspgPins; <RESETFLAG (SEQF)>
  *HLLHHLLH* T0, mspgPins;                      "test the done pin"
  *10011001* T0, mspgPins; <RPT MatchPipeline>

  *11111111* T1, mspgPins; <FAIL_SEQF, TC_OFF>
  *HLLHHLLH* T0, mspgPins;                      "test the done pin"
  *HLHHHLHH* T1, mspgPins; <CENDLOOPA SEQF>     "second match loop"
  *10111011* T1, mspgPins; <SELECT 1>           "next packet"
  *LHHLLHHL* T1, mspgPins; <RPT SendPipeline>
  *01100110* T1, mspgPins; <RPT 266>            "output next packet from DSP send"
  *HLLHHLLH* T1, mspgPins; <CLOOPA 600>
  *10011001* T1, mspgPins; <RESETFLAG (SEQF)>
  *LLHLLLHL* T2, mspgPins;                      "test done bit"
    
  *11111111* T2, mspgPins; <RPT MatchPipeline>
  *HLHHHLHH* T2, mspgPins;
  *HLHHHLHH* T2, mspgPins;
  *10111011* T2, mspgPins; <CENDLOOPA SEQF>     "site resync loop"
  *LHHLLHHL* T2, mspgPins; 
  *LHHLLHHL* T2, mspgPins; <TC_ON>
  *01100110* T2, mspgPins; <LOOPA 100>          "timeout number of loops"
  *HLLHHLLH* T2, mspgPins; <COND USBF>
  *10011001* T2, mspgPins; 
  *LLHLLLHL* T2, mspgPins; <CRET>               "RET is gated by USBF"

  *10011001* T2, mspgPins; 
  *11111111* T3, mspgPins; <ENDLOOPA> 
  *HLHHHLHH* T2, mspgPins;
  *HLHHHLHH* T2, mspgPins; <CJMP timeout>
  *HLHHHLHH* T2, mspgPins; <CJMP jmplbl1>

$timeout   
  *HLHHHLHH* T3, mspgPins; <STOP_FAIL>          "timeout error"
  *10111011* T3, mspgPins;
  *LHHLLHHL* T3, mspgPins; <USEQ_END>            "end of uSequencer 1"
$MSMatch2  
  *01100110* T3, mspgPins; <USEQ 200>               "start of uSequencer 2"
$jmplbl1
  *HLLHHLLH* T3, mspgPins; <SELECT 2>           "block of packets"
  *10011001* T3, mspgPins; <RPT SendPipeline>
  
  *LLHLLLHL* T3, mspgPins; 
  *10111011* T3, mspgPins;  <USEQ_END>            "end of uSequencer 2"
$MSMatch3
  *01100110* T2, mspgPins; <USEQ 19>               "start of uSequencer Error must be >= 20"
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <LoopA 10, USEQ_WAIT>   " error invalid msg"
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <EndLoopA>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <USEQ_END>
$MSMatch4
  *01100110* T2, mspgPins; <USEQ 65535>               "start of uSequencer largest value allowed"
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <CloopA 10, USEQ_WAIT>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <CEndloopA F2>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <Cond F1>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <USEQ_END>
$MSMatch5
  *01100110* T2, mspgPins; <USEQ 65536>               "start of uSequencer error value to large."
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <Select 0>
  *10011001* T2, mspgPins; <rpt 400>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <next SRef1>             " error not subset of mspgPins"
  *10011001* T2, mspgPins; <next SRef2>             " ok, contians subset of mspgPins"
  *10011001* T2, mspgPins; <next SRef3>             " ok contains same pins as mspgPins"
  *10011001* T2, mspgPins; <next SRef4>             " error contains one pin not in mspgPins"
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <USEQ_END>
  *01100110* T2, mspgPins; <USEQ 200>               "start of uSequencer error mixed WFTRefs"
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T3, mspgPins; 
  *10011001* T3, mspgPins; 
  *10011001* T3, mspgPins; 
  *10011001* T3, mspgPins; 
  *10011001* T3, mspgPins; <USEQ_END>
  *10011001* T2, mspgPins; <USEQ 300>               "start of uSequencer error mixed UseqPins"
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins2; 
  *10011001* T2, mspgPins2; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <USEQ_END>

  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <USEQ_END>
$MSMatch6
  *01100110* T2, mspgPins; <USEQ 20>               "min useq sub size"
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <USEQ_END>
$MSMatch7
  *01100110* T2, mspgPins; <USEQ 20>               "error need 3 vectors in subr."
  *10011001* T2, mspgPins; <USEQ_END>

  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <CLOOPA 100>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <CENDLOOPA F1>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <JSR sub1>
  *10011001* T2, mspgPins;  
  *10011001* T2, mspgPins;  <CJSR sub1>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <JSRI>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <CJSRI>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <LOOP_CPU>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <ENDLOOP_CPU>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <CRET>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <STOP_IDLE>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; <STOP_KA> 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <MATCHVECTOR 200>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <TC_ON>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <TC_OFF>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <RPT_CPU>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <LoopE 10>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <EndLoopE>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <LoopF 20>
  *10011001* T2, mspgPins;  
  *10011001* T2, mspgPins;  <EndLoopF>
  *10011001* T2, mspgPins;  <LoopG 30>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <EndLoopG>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <LoopH 40>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <EndLoopH>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <LOOPB 60>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <ENDLOOPB>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <CLoopE 10>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <CEndLoopE SEQF>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <CLoopF 20>
  *10011001* T2, mspgPins;  
  *10011001* T2, mspgPins;  <CEndLoopF SEQF>
  *10011001* T2, mspgPins;  <CLoopG 30>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <CEndLoopG SEQF>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <CLoopH 40>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <CEndLoopH SEQF>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <CLOOPD 60>
  *10011001* T2, mspgPins;
  *10011001* T2, mspgPins;  <CENDLOOPD SEQF>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <RPT 10000000>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins;  <USEQ_WAIT>
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 
  *10011001* T2, mspgPins; 

}









