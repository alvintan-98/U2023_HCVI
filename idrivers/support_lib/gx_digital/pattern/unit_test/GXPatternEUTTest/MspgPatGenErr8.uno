Unison:U1.0:S4.1;
Pattern MspgPat {
Type USeq;
PinList = "AllPinsMspg"; 
PinUsage "AllPinsMspg" = GX;
AliasMap LTXC_MSDMap; 
Default WaveformTable T0;
Default Vector    *00000000 XXXXXXXX*;

SendRef SRef1 = "PG1";

/* PPPPPPPP PPPPPPPPP  */
/* 00000000 000000000  */
/* 00000000 333333334  */
/* 01234567 234567897  */
$MSMatch1
$MSPatchX
  *XXXXXXXX XXXXXXXX* T0; <USEQ 250>               "start of uSequencer 1"
  *11111111 00000000* T0; <SELECT 0>           "1st packet"
  *HLHHHLHH LLLLLLLL* T0; <RPT SendPipeline>
  *10111011 00000000* T0; <RPT 266>            "output next packet from DSP send"
  *10111011 00000000* T0; <FAIL_SEQF>
  *LHHLLHHL LLLLLLLL* T0; <CLOOPA 600>
  *01100110 00000000* T0; <RESETFLAG (SEQF)>
  *HLLHHLLH LLLLLLLL* T0;                      "test the done pin"
  *10011001 00000000* T0; <RPT MatchPipeline>

  *11111111 00000000* T0;
  *HLHHHLHH LLLLLLLL* T0; <CENDLOOPA SEQF>     "second match loop"
  *10111011 00000000* T0; <SELECT 1>           "next packet"
  *LHHLLHHL LLLLLLLL* ; <RPT SendPipeline>
  *01100110 00000000* ; <RPT 266>            "output next packet from DSP send"
  *HLLHHLLH LLLLLLLL* ; <CLOOPA 600>
  *10011001 00000000* ; <RESETFLAG (SEQF)>
  *LLHLLLHL LLLLLLLL* ;                      "test done bit"
    
  *11111111 00000000* ; <RPT MatchPipeline>
  *HLHHHLHH LLLLLLLL* ;
  *10111011 00000000* ; <CENDLOOPA SEQF>     "site resync loop"
  *LHHLLHHL LLLLLLLL* ; 
  *01100110 00000000* ; <COND SEQF>
  *HLLHHLLH LLLLLLLL* ; <CJMP MatchTimeout1>
  *LHHLLHHL LLLLLLLL* ; 
  *10011001 00000000* ; <RET>

$MatchTimeout1
  *HLHHHLHH LLLLLLLL* ; <USEQ_FAIL>          "timeout error"
  *10111011 00000000* ;
  *LHHLLHHL LLLLLLLL* ; <USEQ_END>            "end of uSequencer 1"
$MSMatch2  
  *01100110 00000000* T3; <USEQ 200>               "start of uSequencer 2"
  *HLLHHLLH LLLLLLLL* T3; <SELECT 2>           "block of packets"
  *10011001 00000000* T3; <RPT SendPipeline>
  
  *LLHLLLHL LLLLLLLL* T3; <LOOPA 20>           "20 packets deep"
  *11111111 00000000* T3; <RPT 266>            "output next packet from DSP send"
  *HLHHHLHH LLLLLLLL* T3;                      "start internal write of packet"    
  *10111011 00000000* T3; <FAIL_SEQF>
  *10111011 00000000* T3; <CLOOPB 6000>
  *LHHLLHHL LLLLLLLL* T3; <RESETFLAG (SEQF)>
  *01100110 00000000* T3;                      "test the done pin"
  *HLLHHLLH LLLLLLLL* T3; <RPT MatchPipeline>
  *10011001 00000000* T3;
  
  *LLHLLLHL LLLLLLLL* T3; <CENDLOOPB SEQF>  
  *11111111 00000000* T3;
  *HLHHHLHH LLLLLLLL* T3; <ENDLOOPA>           "alternative site resync loop"    
  *01100110 00000000* T3; <COND SEQF>
  *HLLHHLLH LLLLLLLL* T3; <CJMP MatchTimeout2>
  *11111111 00000000* T3;
  *10011001 00000000* T3; <RET>

$MatchTimeout2
  *11111111 00000000* T3; <USEQ_FAIL>
  *HLHHHLHH LLLLLLLL* T3; 
  *10111011 00000000* T3; <USEQ_END>            "end of uSequencer 2"

  *11111111 * T32; <USEQ 200>          "start of uSequencer 3"
  *HLHHHLHH * T32; 
  *HLHHHLHH * T32; 
  *HLHHHLHH * T32; 
  *10111011 * T32; <USEQ_END>           "end of uSequencer 3"

}















