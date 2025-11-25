Unison:U0.2:S4.3;

Pattern PatternD96_MatchCLoop_StopOnFail {
Type Logic;

PinList = "D96_AllPins";
PinUsage  "D96_AllPins" = D96;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

SendRef SendRef_MatchLoop = "D96_DspSend_MatchLoop_Pins";

Comment = "
                 --------- --------- --------- ---------
                 D96_PinsA D96_PinsB D96_PinsC D96_PinsD
                 --------- --------- --------- ---------
                 PPPPPPPP  PPPPPPPP  PPPPPPPP  PPPPPPPP
                 AAAAAAAA  BBBBBBBB  CCCCCCCC  DDDDDDDD
                 00000000  00000000  00000000  00000000
                 01234567  01234567  01234567  01234567
                 --------- --------- --------- ---------
                 Input     Output    Bidirect  Bidirect
                 --------- --------- --------- ---------

";

                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *00000000  LLLLLLLL  00000000  LLLLLLLL*;
                *11111111  HHHHHHHH  11111111  HHHHHHHH*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *00000000  LLLLLLLL  LLLLLLLL  00000000*;
                *11111111  HHHHHHHH  HHHHHHHH  11111111*; <SELECT 0>

$RPT_LABEL      *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <RPT 101>

                *01010101  LHLHLHLH  01010101  LHLHLHLH*;
                *10101010  HLHLHLHL  10101010  HLHLHLHL*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *10101010  HLHLHLHL  HLHLHLHL  10101010*;
                *01010101  LHLHLHLH  HHLHLHLH  01010101*; "fail on PC00"
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;

                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <RPT SendPipeline>
                *10000000  HLLLLLLL  01111111  LHHHHHHH*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH*; <TC_OFF, FAIL_SEQF> "Disable test counter & redirect fails to SEQF before entering MATCH loop"
                *00100000  LLHLLLLL  11011111  HHLHHHHH*; <CLoopA 15>
                *00010000  LLLHLLLL  11101111  HHHLHHHH*; <RESETFLAG (SEQF)>
                *00001000  LLLLHLLL  11110111  HHHHLHHH*;
                *00000000  LLLLLHLL  11111011  HHHHHLHH*; <NEXT SendRef_MatchLoop>
                *00000010  LLLLLLHL  11111101  HHHHHHLH*;
                *00000001  LLLLLLLH  11111110  HHHHHHHL*;
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <RPT 96> "<RPT MatchPipeline>"
                *00000010  LLLLLLHL  11111101  HHHHHHLH*;
                *00000100  LLLLLHLL  11111011  HHHHHLHH*;
                *00001000  LLLLHLLL  11110111  HHHHLHHH*;
                *00010000  LLLHLLLL  11101111  HHHLHHHH*;
                *00100000  LLHLLLLL  11011111  HHLHHHHH*; <CEndLoopA SEQF>
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <TC_ON, FAIL_ON> "Enable test counter & fails after existing MATCH loop"
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <COND SEQF>
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <CJMP Match_Timeout>
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <JMP Match_Pass>
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
$Match_Timeout  *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*; <STOP_IDLE>
$Match_Pass     *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH*;
                *10000000  HLLLLLLL  01111111  LHHHHHHH*;
                *10000000  HLLLLLLL  01111111  LHHHHHHH*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH*;
                *00100000  LLHLLLLL  11011111  HHLHHHHH*;
                *00010000  LLLHLLLL  11101111  HHHLHHHH*;
                *00001000  LLLLHLLL  11110111  HHHHLHHH*;
                *00000100  LLLLLHLL  11111011  HHHHHLHH*;
                *00000010  LLLLLLHL  11111101  HHHHHHLH*;
                *00000001  LLLLLLLH  11111110  HHHHHHHL*;
                *00000010  LLLLLLHL  11111101  HHHHHHLH*;
                *00000100  LLLLLHLL  11111011  HHHHHLHH*;
                *00001000  LLLLHLLL  11110111  HHHHLHHH*;
                *00010000  LLLHLLLL  11101111  HHHLHHHH*;
                *00100000  LLHLLLLL  11011111  HHLHHHHH*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH*;
                *10000000  HLLLLLLL  01111111  LHHHHHHH*;

                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
}
