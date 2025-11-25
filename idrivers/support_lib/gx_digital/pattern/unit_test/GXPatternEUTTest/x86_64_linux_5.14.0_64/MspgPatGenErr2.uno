Unison:U1.0:S4.1;
Pattern MspgPat {
Type USeq;
PinList = "AllPinsMspg"; 
PinUsage "AllPinsMspg" = GX;
AliasMap LTXC_MSDMap; 
Default WaveformTable T0;

USeqPins mspgPins = "AllInsDR";
SendRef SRef1 = "PG1";

/* PPPPPPPP P  */
/* 00000000 0  */
/* 00000000 4  */
/* 01234567 7  */
$MSMatch1
$MSPatchX
  *XXXXXXXX * T0, mspgPins; <USEQ 250>               "start of uSequencer 1"
  *11111111 * T0, mspgPins; <SELECT 0>           "1st packet"
  *HLHHHLHH * T0, mspgPins; <RPT SendPipeline>
  *10111011 * T0, mspgPins; <RPT 266>            "output next packet from DSP send"
  *10111011 * T0, mspgPins; <FAIL_SEQF>
  *LHHLLHHL * T0, mspgPins; <CLOOPA 600>
  *01100110 * T0, mspgPins; <RESETFLAG (SEQF)>
  *HLLHHLLH * T0, mspgPins;                      "test the done pin"
  *10011001 * T0, mspgPins; <RPT MatchPipeline>

  *11111111 * T0, mspgPins;
  *HLHHHLHH * T0, mspgPins; <CENDLOOPA SEQF>     "second match loop"
  *10111011 * T0, mspgPins; <SELECT 1>           "next packet"
  *LHHLLHHL * mspgPins; <RPT SendPipeline>
  *01100110 * mspgPins; <RPT 266>            "output next packet from DSP send"
  *HLLHHLLH * mspgPins; <CLOOPA 600>
  *10011001 * mspgPins; <RESETFLAG (SEQF)>
  *LLHLLLHL * mspgPins;                      "test done bit"
    
  *11111111 * mspgPins; <RPT MatchPipeline>
  *HLHHHLHH * mspgPins;
  *10111011 * mspgPins; <CENDLOOPA SEQF>     "site resync loop"
  *LHHLLHHL * mspgPins; 
  *01100110 * mspgPins; <COND SEQF>
  *HLLHHLLH * mspgPins; <CJMP MatchTimeout1>
  *LHHLLHHL * mspgPins; 
  *10011001 * mspgPins; <RET>

$MatchTimeout1
  *HLHHHLHH * mspgPins; <USEQ_FAIL>          "timeout error"
  *10111011 * mspgPins;
  *LHHLLHHL * mspgPins; <USEQ_END>            "end of uSequencer 1"
$MSMatch2  
  *01100110 * T3, mspgPins; <USEQ 200>               "start of uSequencer 2"
  *HLLHHLLH * T3, mspgPins; <SELECT 2>           "block of packets"
  *10011001 * T3, mspgPins; <RPT SendPipeline>
  
  *LLHLLLHL * T3, mspgPins; <LOOPA 20>           "20 packets deep"
  *11111111 * T3, mspgPins; <RPT 266>            "output next packet from DSP send"
  *HLHHHLHH * T3, mspgPins;                      "start internal write of packet"    
  *10111011 * T3, mspgPins; <FAIL_SEQF>
  *10111011 * T3, mspgPins; <CLOOPB 6000>
  *LHHLLHHL * T3, mspgPins; <RESETFLAG (SEQF)>
  *01100110 * T3, mspgPins;                      "test the done pin"
  *HLLHHLLH * T3, mspgPins; <RPT MatchPipeline>
  *10011001 * T3, mspgPins;
  
  *LLHLLLHL * T3, mspgPins; <CENDLOOPB SEQF>  
  *11111111 * T3, mspgPins;
  *HLHHHLHH * T3, mspgPins; <ENDLOOPA>           "alternative site resync loop"    
  *01100110 * T3, mspgPins; <COND SEQF>
  *HLLHHLLH * T3, mspgPins; <CJMP MatchTimeout2>
  *11111111 * T3, mspgPins;
  *10011001 * T3, mspgPins; <RET>

$MatchTimeout2
  *11111111 * T3, mspgPins; <USEQ_FAIL>
  *HLHHHLHH * T3, mspgPins; 
  *10111011 * T3, mspgPins; <USEQ_END>            "end of uSequencer 2"

  *11111111 * T3, mspgPins; <USEQ 200>          "start of uSequencer 3"
  *HLHHHLHH * T3, mspgPins; 
  *HLHHHLHH * T3, mspgPins; 
  *HLHHHLHH * T3, mspgPins; 
  *10111011 * T3, mspgPins; <USEQ_END>           "end of uSequencer 3"
}
















