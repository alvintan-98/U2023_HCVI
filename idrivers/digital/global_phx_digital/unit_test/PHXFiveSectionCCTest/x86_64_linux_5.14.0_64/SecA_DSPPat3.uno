Unison:U1.0d:S5.4;
Pattern SecA_DSPPat3 {
Type Logic;
PinList = "SecA_Hd1";
PinUsage "SecA_Hd1" = D96;
PinUsage "SecA_Hd1" = GX;
AliasMap WFCompilerAliasMap;
Default WaveformTable SecA_W0;

SendRef SecA_Send3 = "P06+P04+P02+P00";
CaptureRef SecA_Capture3 = "P07+P05+P03+P01";


$SecA_DSPPat3
*xxxx xxxx xxxx xxxx x*; "Send on P06+P04+P02+P00" 
*xxxx xxxx xxxx xxxx x*; <SELECT 0> "Capture on P07+P05+P03+P01" 
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 224>
*LLLL 0000 LLLL 0000 x*;
*LLLL 0000 RRRR DDDD x*; <NEXT SecA_Send3,NEXT SecA_Capture3>
*LLLL 0000 RRRR DDDD x*; <NEXT SecA_Send3,NEXT SecA_Capture3>
*LLLL 0000 RRRR DDDD x*; <NEXT SecA_Send3,NEXT SecA_Capture3>
*HHHH 1111 HHHH 1111 x*; <SETFLAG (F1)>
$LoopFlagF1
*xxxx xxxx xxxx xxxx x*; <RPT 15>
*xxxx xxxx 1010 HLHL x*;
*xxxx xxxx xxxx xxxx x*; <COND F1>
*0011 LLHH xxxx xxxx x*; <CJMP LoopFlagF1>
*xxxx xxxx xxxx xxxx x*; <RPT 15>
*LLLL 0000 RRRR DDDD x*; <NEXT SecA_Send3,NEXT SecA_Capture3>
*LLLL 0000 RRRR DDDD x*; <NEXT SecA_Send3,NEXT SecA_Capture3>
*LLLL 0000 RRRR DDDD x*; <NEXT SecA_Send3,NEXT SecA_Capture3>
*HHHH 1111 HHHH 1111 x*;
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 26>
$EndSA
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 10>
$LAST
*xxxx xxxx xxxx xxxx x*;
}
