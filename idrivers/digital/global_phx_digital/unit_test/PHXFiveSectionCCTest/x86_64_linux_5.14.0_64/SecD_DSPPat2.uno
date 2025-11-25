Unison:U1.0d:S5.4;
Pattern SecD_DSPPat2 {
Type Logic;
PinList = "SecD_Hd1";
PinUsage "SecD_Hd1" = D96;
PinUsage "SecD_Hd1" = GX;
AliasMap WFCompilerAliasMap;
Default WaveformTable SecD_W0;

SendRef SecD_Send2 = "P58+P56+P54+P52+P50";
CaptureRef SecD_Capture2 = "P59+P57+P55+P53+P51";


$SecD_DSPPat2
*xxxx xxxx xxxx xxxx x*; "Send on P26+P24+...+P18" 
*xxxx xxxx xxxx xxxx x*; <SELECT 0> "Capture on P27+P25+...+P19" 
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 224>
*LLLL 0000 LLLL 0000 x*;
*LLRR 00DD RRRL DDD0 x*; <NEXT SecD_Send2,NEXT SecD_Capture2>
*LLRR 00DD RRRL DDD0 x*; <NEXT SecD_Send2,NEXT SecD_Capture2>
*LLRR 00DD RRRL DDD0 x*; <NEXT SecD_Send2,NEXT SecD_Capture2>
*HHHH 1111 HHHH 1111 x*; <SETFLAG (F1)>
$LoopFlagF1
*xxxx xxxx xxxx xxxx x*; <RPT 15>
*xxxx xxxx 1010 HLHL x*;
*xxxx xxxx xxxx xxxx x*; <COND F1>
*0011 LLHH xxxx xxxx x*; <CJMP LoopFlagF1>
*xxxx xxxx xxxx xxxx x*; <RPT 15>
*LLRR 00DD RRRL DDD0 x*; <NEXT SecD_Send2,NEXT SecD_Capture2>
*HHHH 1111 HHHH 1111 x*;
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 26>
$EndSA
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 10>
$LAST
*xxxx xxxx xxxx xxxx x*;
}
