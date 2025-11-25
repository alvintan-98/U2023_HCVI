Unison:U1.0:S4.1;
Pattern MspgPat {
Type USeq;
PinList = "AllPinsMspg"; 
PinUsage "AllPinsMspg" = GX;
AliasMap LTXC_MSDMap; 
Default WaveformTable T0;
Default Vector *XXXXXXXX XXXXXXXX*;

USeqPins mspgPins = "P072+P073+P074+P075+P076";
USeqPins mspgPins2 = "P069+P070+P071";
SendRef SRef1 = "PG1";

/* PPPPPPPP PPPPPPPPP  */
/* 00000000 000000000  */
/* 00000000 333333334  */
/* 01234567 234567897  */
$MSMatch1
$MSPatchX
  *XXXXX* T0, mspgPins; <USEQ 250>               "start of uSequencer 1"
  *11111* T0, mspgPins; <SELECT 0>           "1st packet"
  *HLHHH* T0, mspgPins; <RPT SendPipeline>
  *10111* T0, mspgPins; <RPT 266>            "output next packet from DSP send"
  *10111* T0, mspgPins; <FAIL_SEQF>
  *LHHLL* T0, mspgPins; <CLOOPA 600>
  *01100* T0, mspgPins; <RESETFLAG (SEQF)>
  *HLLHH* T0, mspgPins;                      "test the done pin"
  *10011* T0, mspgPins; <RPT MatchPipeline>

  *11111* T0, mspgPins;
  *HLHHH* T0, mspgPins; <CENDLOOPA SEQF>     "second match loop"
  *10111* T0, mspgPins; <SELECT 1>           "next packet"
  *LHHLL* mspgPins; <RPT SendPipeline>
  *01100* mspgPins; <RPT 266>            "output next packet from DSP send"
  *HLLHH* mspgPins; <CLOOPA 600>
  *10011* mspgPins; <RESETFLAG (SEQF)>
  *LLHLL* mspgPins;                      "test done bit"
    
  *11111* mspgPins; <RPT MatchPipeline>
  *HLHHH* mspgPins;
  *10111* mspgPins; <CENDLOOPA SEQF>     "site resync loop"
  *LHHLL* mspgPins; 
  *01100* mspgPins; <COND SEQF>
  *HLLHH* mspgPins; <CJMP MatchTimeout1>
  *LHHLL* mspgPins; 
  *10011* mspgPins; <RET>

$MatchTimeout1
  *HLHHH* mspgPins; <USEQ_FAIL>          "timeout error"
  *10111* mspgPins;
  *LHHLL* mspgPins; <USEQ_END>            "end of uSequencer 1"
$MSMatch2  
  *01100* T3, mspgPins; <USEQ 200>               "start of uSequencer 2"
  *HLLHH* T3, mspgPins; <SELECT 2>           "block of packets"
  *10011* T3, mspgPins; <RPT SendPipeline>
  
  *LLHLL* T3, mspgPins; <LOOPA 20>           "20 packets deep"
  *11111* T3, mspgPins; <RPT 266>            "output next packet from DSP send"
  *HLHHH* T3, mspgPins;                      "start internal write of packet"    
  *10111* T3, mspgPins; <FAIL_SEQF>
  *10111* T3, mspgPins; <CLOOPB 6000>
  *LHHLL* T3, mspgPins; <RESETFLAG (SEQF)>
  *01100* T3, mspgPins;                      "test the done pin"
  *HLLHH* T3, mspgPins; <RPT MatchPipeline>
  *10011* T3, mspgPins;
  
  *LLHLL* T3, mspgPins; <CENDLOOPB SEQF>  
  *11111* T3, mspgPins;
  *HLHHH* T3, mspgPins; <ENDLOOPA>           "alternative site resync loop"    
  *01100* T3, mspgPins; <COND SEQF>
  *HLLHH* T3, mspgPins; <CJMP MatchTimeout2>
  *11111* T3, mspgPins;
  *10011* T3, mspgPins; <RET>

$MatchTimeout2
  *11111* T3, mspgPins; <USEQ_FAIL>
  *HLHHH* T3, mspgPins; 
  *10111* T3, mspgPins; <USEQ_END>            "end of uSequencer 2"

  *111 * T3, mspgPins2; <USEQ 200>          "start of uSequencer 3"
  *HLH * T3, mspgPins2; 
  *HLH * T3, mspgPins2; 
  *HLH * T3, mspgPins2; 
  *101 * T3, mspgPins2; <USEQ_END>           "end of uSequencer 3"

}















