Unison:U1.0d:S5.4;
Pattern SecB_DSPPat2 {
Type Logic;
PinList = "SecB_Hd1";
PinUsage "SecB_Hd1" = D96;
PinUsage "SecB_Hd1" = GX;
AliasMap WFCompilerAliasMap;
Default WaveformTable SecB_W0;

SendRef SecB_Send2 = "P26+P24+P22+P20+P18";
CaptureRef SecB_Capture2 = "P27+P25+P23+P21+P19";


$SecB_DSPPat2
*xxxx xxxx xxxx xxxx x*; "Send on P26+P24+...+P18" 
*xxxx xxxx xxxx xxxx x*; <SELECT 0> "Capture on P27+P25+...+P19" 
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 224>
*LLLL 0000 LLLL 0000 x*;
*LLRR 00DD RRRL DDD0 x*; <NEXT SecB_Send2,NEXT SecB_Capture2>
*LLRR 00DD RRRL DDD0 x*; <NEXT SecB_Send2,NEXT SecB_Capture2>
*LLRR 00DD RRRL DDD0 x*; <NEXT SecB_Send2,NEXT SecB_Capture2>
*HHHH 1111 HHHH 1111 x*; <SETFLAG (F1)>
$LoopFlagF1
*xxxx xxxx xxxx xxxx x*; <RPT 15>
*xxxx xxxx 1010 HLHL x*;
*xxxx xxxx xxxx xxxx x*; <COND F1>
*0011 LLHH xxxx xxxx x*; <CJMP LoopFlagF1>
*xxxx xxxx xxxx xxxx x*; <RPT 15>
*LLRR 00DD RRRL DDD0 x*; <NEXT SecB_Send2,NEXT SecB_Capture2>
*HHHH 1111 HHHH 1111 x*;
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 26>
$EndSA
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 10>
$LAST
*xxxx xxxx xxxx xxxx x*;
}
