Unison:U0.2:S4.3;

Pattern PatternGX1_MatchLoop_StopOnFail {
Type Logic;

PinList = "GX1_AllPins";
PinUsage  "GX1_AllPins" = GX;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

SendRef SendRef_MatchLoop = "GX1_DspSend_MatchLoop_Pins";

Comment = "
                 --------- --------- --------- ---------
                 GX1_PinsE GX1_PinsF GX1_PinsG GX1_PinsH
                 --------- --------- --------- ---------
                 PPPPPPPP  PPPPPPPP  PPPPPPPP  PPPPPPPP
                 EEEEEEEE  FFFFFFFF  GGGGGGGG  HHHHHHHH
                 00000000  00000000  00000000  00000000
                 01234567  01234567  01234567  01234567
                 --------- --------- --------- ---------
                 Output    Input     Bidirect  Bidirect
                 --------- --------- --------- ---------
";

                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *LLLLLLLL  00000000  LLLLLLLL  00000000*;
                *HHHHHHHH  11111111  HHHHHHHH  11111111*; <SELECT 0>
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <RPT 124>
                *LLLLLLLL  00000000  00000000  LLLLLLLL*;
                *HHHHHHHH  11111111  11111111  HHHHHHHH*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <RPT 124> "<RPT SendPipeline>"
                *LHLHLHLH  01010101  LHLHLHLH  01010101*;
                *HLHLHLHL  10101010  HLHLHLHL  10101010*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *HLHLHLHL  10101010  10101010  HLHLHLHL*;
                *HHLHLHLH  01010101  01010101  LHLHLHLH*; "fail on PE00"
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*; <TC_OFF, FAIL_SEQF> "Disable test counter & redirect fails to SEQF before entering MATCH loop"
                *HHLHHLHH  11011011  LLHLLHLL  00100100*; <CLoopA 15>
                *HHHLLHHH  11100111  LLLHHLLL  00011000*; <RESETFLAG (SEQF)>
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHLHHLHH  1S011011  LLHLLHLL  00100100*; <NEXT SendRef_MatchLoop>
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*; <RPT 124> "<RPT MatchPipeline>"
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *LHHHHHHL  01111110  HLLLLLLH  10000001*; <CEndLoopA SEQF>
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <TC_ON, FAIL_ON> "Enable test counter & fails after existing MATCH loop"
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <COND SEQF>
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <CJMP Match_Timeout>
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <JMP Match_Pass>
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
$Match_Timeout  *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <STOP_FAIL>
$Match_Pass     *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
}
