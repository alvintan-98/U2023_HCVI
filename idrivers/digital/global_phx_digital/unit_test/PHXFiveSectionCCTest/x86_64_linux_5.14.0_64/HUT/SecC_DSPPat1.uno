Unison:U1.0d:S5.4;
Pattern SecC_DSPPat1 {
Type Logic;
PinList = "SecC_Hd1";
PinUsage "SecC_Hd1" = D96;
PinUsage "SecC_Hd1" = GX;
AliasMap WFCompilerAliasMap;
Default WaveformTable SecC_W0;

SendRef SecC_Send1 = "P16";
CaptureRef SecC_Capture1 = "P17";


$SecC_DSPPat1
*xxxx xxxx xxxx xxxx x*; "Send on P16"
*xxxx xxxx xxxx xxxx x*; <SELECT 0> "Capture on P17"
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 224>
*LLLL 0000 LLLL 0000 x*;
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*HHHH 1111 HHHH 1111 x*;
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*HHHH 1111 HHHH 1111 x*;
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*HHHH 1111 HHHH 1111 x*;
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*HHHH 1111 HHHH 1111 x*;
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*LLLL 0000 LLLR 000D x*; <NEXT SecC_Send1,NEXT SecC_Capture1>
*HHHH 1111 HHHH 1111 x*;
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 26>
$EndSA
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 10>
$LAST
*xxxx xxxx xxxx xxxx x*;
}
