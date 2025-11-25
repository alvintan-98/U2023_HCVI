Unison:U1.0:S4.1;
Pattern MspgPat {
Type USeq;
PinList = "AllPinsMspg"; 
PinUsage "AllPinsMspg" = GX;
AliasMap LTXC_MSDMap; 
Default WaveformTable T0;
Default Vector    *00000000 XXXXXXXX*;
Default Background    *00000000 XXXXXXXX*;
Background BG1   *00000000 XXXXXXXX*;

USeqPins mspgPins = "AllPinsMspg";
USeqPins mspgPins2 = "AllInsDR";
SendRef SRef1 = "PG1";

/* PPPPPPPP PPPPPPPPP  */
/* 00000000 000000000  */
/* 00000000 333333334  */
/* 01234567 234567897  */
$MSMatch1
$MSPatchX
  *XXXXXXXX XXXXXXXX* T0, mspgPins; <USEQ 250>               "start of uSequencer 1"
  *11111111 00000000* T0, mspgPins; <SELECT 0>           "1st packet"
  *HLHHHLHH LLLLLLLL* T0, mspgPins; <RPT SendPipeline>
  *10111011 00000000* T0, mspgPins; <RPT 266>            "output next packet from DSP send"
  *10111011 00000000* T0, mspgPins; <FAIL_SEQF>
  *LHHLLHHL LLLLLLLL* T0, mspgPins; <CLOOPA 600>
  *01100110 00000000* T0, mspgPins; <RESETFLAG (SEQF)>
  *HLLHHLLH LLLLLLLL* T0, mspgPins;                      "test the done pin"
  *10011001 00000000* T0, mspgPins; <RPT MatchPipeline>

  *11111111 00000000* T0, mspgPins;
  *HLHHHLHH LLLLLLLL* T0, mspgPins; <CENDLOOPA SEQF>     "second match loop"
  *10111011 00000000* T0, mspgPins; <SELECT 1>           "next packet"
  *LHHLLHHL LLLLLLLL* mspgPins; <RPT SendPipeline>
  *01100110 00000000* mspgPins; <RPT 266>            "output next packet from DSP send"
  *HLLHHLLH LLLLLLLL* mspgPins; <CLOOPA 600>
  *10011001 00000000* mspgPins; <RESETFLAG (SEQF)>
  *LLHLLLHL LLLLLLLL* mspgPins;                      "test done bit"
    
  *11111111 00000000* mspgPins; <RPT MatchPipeline>
  *HLHHHLHH LLLLLLLL* mspgPins;
  *10111011 00000000* mspgPins; <CENDLOOPA SEQF>     "site resync loop"
  *LHHLLHHL LLLLLLLL* mspgPins; 
  *01100110 00000000* mspgPins; <COND SEQF>
  *HLLHHLLH LLLLLLLL* mspgPins; <CJMP MatchTimeout1>
  *LHHLLHHL LLLLLLLL* mspgPins; 
  *10011001 00000000* mspgPins; <RET>

$MatchTimeout1
  *HLHHHLHH LLLLLLLL* mspgPins; <USEQ_FAIL>          "timeout error"
  *10111011 00000000* mspgPins;
  *LHHLLHHL LLLLLLLL* mspgPins; <USEQ_END>            "end of uSequencer 1"
$MSMatch2  
  *01100110 00000000* T3, mspgPins; <USEQ 200>               "start of uSequencer 2"
  *HLLHHLLH LLLLLLLL* T3, mspgPins; <SELECT 2>           "block of packets"
  *10011001 00000000* T3, mspgPins; <RPT SendPipeline>
  
  *LLHLLLHL LLLLLLLL* T3, mspgPins; <LOOPA 20>           "20 packets deep"
  *11111111 00000000* T3, mspgPins; <RPT 266>            "output next packet from DSP send"
  *HLHHHLHH LLLLLLLL* T3, mspgPins;                      "start internal write of packet"    
  *10111011 00000000* T3, mspgPins; <FAIL_SEQF>
  *10111011 00000000* T3, mspgPins; <CLOOPB 6000>
  *LHHLLHHL LLLLLLLL* T3, mspgPins; <RESETFLAG (SEQF)>
  *01100110 00000000* T3, mspgPins;                      "test the done pin"
  *HLLHHLLH LLLLLLLL* T3, mspgPins; <RPT MatchPipeline>
  *10011001 00000000* T3, mspgPins;
  
  *LLHLLLHL LLLLLLLL* T3, mspgPins; <CENDLOOPB SEQF>  
  *11111111 00000000* T3, mspgPins;
  *HLHHHLHH LLLLLLLL* T3, mspgPins; <ENDLOOPA>           "alternative site resync loop"    
  *01100110 00000000* T3, mspgPins; <COND SEQF>
  *HLLHHLLH LLLLLLLL* T3, mspgPins; <CJMP MatchTimeout2>
  *11111111 00000000* T3, mspgPins;
  *10011001 00000000* T3, mspgPins; <RET>

$MatchTimeout2
  *11111111 00000000* T3, mspgPins; <USEQ_FAIL>
  *HLHHHLHH LLLLLLLL* T3, mspgPins; 
  *10111011 00000000* T3, mspgPins; <USEQ_END>            "end of uSequencer 2"

  *11111111 * T3, mspgPins2; <USEQ 200>          "start of uSequencer 3"
  *HLHHHLHH * T3, mspgPins2; 
  *HLHHHLHH * T3, mspgPins2; 
  *HLHHHLHH * T3, mspgPins2; 
  *10111011 * T3, mspgPins2; <USEQ_END>           "end of uSequencer 3"

}















