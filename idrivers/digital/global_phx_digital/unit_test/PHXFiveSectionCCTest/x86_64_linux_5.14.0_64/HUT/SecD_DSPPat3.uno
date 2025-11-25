Unison:U1.0d:S5.4;
Pattern SecD_DSPPat3 {
Type Logic;
PinList = "SecD_Hd1";
PinUsage "SecD_Hd1" = D96;
PinUsage "SecD_Hd1" = GX;
AliasMap WFCompilerAliasMap;
Default WaveformTable SecD_W0;

CaptureRef SecD_Capture3 = "P63";


$SecD_DSPPat3
*xxxx xxxx xxxx xxxx x*; "Capture on P63"
*xxxx xxxx xxxx xxxx x*; <SELECT 0>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 224>
*LLLL 0000 LLLL 0000 x*;
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 1000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 1000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*HHHH 1111 HHHH 1111 x*;
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 1000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 1000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*HHHH 1111 HHHH 1111 x*;
*LLLL 1000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 1000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 0000 LLLL 0000 x*; <NEXT SecD_Capture3>
*LLLL 1000 LLLL 0000 x*; <NEXT SecD_Capture3>
*HHHH 1111 HHHH 1111 x*;
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 26>
$EndSA
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 10>
$LAST
*xxxx xxxx xxxx xxxx x*;
}
