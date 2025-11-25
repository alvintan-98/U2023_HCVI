Unison:U1.0d:S5.4;
Pattern SecA_DSPPat2 {
Type Logic;
PinList = "SecA_Hd1";
PinUsage "SecA_Hd1" = D96;
AliasMap WFCompilerAliasMap;
Default WaveformTable SecA_W0;

SendRef SecA_Send2 = "P14";


$SecA_DSPPat2
*xxxx xxxx xxxx xxxx x*; "Serial Send on P14"
*xxxx xxxx xxxx xxxx x*; <SELECT 0>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 96>
*LLLL 0000 LLLL 0000 x*;
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HHHH 1111 HHHH 1111 x*;
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HHHH 1111 HHHH 1111 x*; <SETFLAG (F1)>
$LoopFlagF1
*xxxx xxxx xxxx xxxx x*; <RPT 15>
*xxxx xxxx 1010 HLHL x*;
*xxxx xxxx xxxx xxxx x*; <COND F1>
*0011 LLHH xxxx xxxx x*; <CJMP LoopFlagF1>
*xxxx xxxx xxxx xxxx x*; <RPT 15>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HHHH 1111 HHHH 1111 x*;
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HHHH 1111 HHHH 1111 x*;
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*LLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HHHH 1111 HHHH 1111 x*;
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HLLL 0000 LLLL 0000 x*; <NEXT SecA_Send2>
*HHHH 1111 HHHH 1111 x*;
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 26>
$EndSA
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 10>
$LAST
*xxxx xxxx xxxx xxxx x*;
}
