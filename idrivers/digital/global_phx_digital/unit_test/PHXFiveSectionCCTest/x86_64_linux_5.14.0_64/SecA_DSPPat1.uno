Unison:U1.0d:S5.4;
Pattern SecA_DSPPat1 {
Comment = "
 ---- ---- ---- ---- -
 PPPP PPPP PPPP PPPP T
 1110 1110 0000 0000 G
 5319 4208 7531 6420 1
 ---- ---- ---- ---- -
 BBBB BBBB OOOO IIII I
";
Type Logic;
PinList = "SecA_Hd1";
PinUsage "SecA_Hd1" = D96;
PinUsage "SecA_Hd1" = GX;
AliasMap WFCompilerAliasMap;
Default WaveformTable SecA_W0;

SendRef SecA_Send1 = "P10+P08+P06";
CaptureRef SecA_Capture1 = "P11+P09+P07";


$SecA_DSPPat1
*xxxx xxxx xxxx xxxx x*; "Send on P10+P08+P06"
*xxxx xxxx xxxx xxxx x*; <SELECT 0> "Capture on P11+P09+P07"
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 224>
*LHLL 0100 LLLL 0000 x*;
*HLRR 10DD RLLH D001 x*; <NEXT SecA_Send1,NEXT SecA_Capture1>
*LHRR 01DD RLHL D010 x*; <NEXT SecA_Send1,NEXT SecA_Capture1>
*HLRR 10DD RHLL D100 x*; <NEXT SecA_Send1,NEXT SecA_Capture1>
*LHRR 01DD RHHH D111 x*; <NEXT SecA_Send1,NEXT SecA_Capture1>
*LHLL 0100 LLLL 0000 x*;
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 26>
$EndSA
*ZZZZ ZZZZ ZZZZ ZZZZ x*; <RPT 10>
$LAST
*xxxx xxxx xxxx xxxx x*;
}
