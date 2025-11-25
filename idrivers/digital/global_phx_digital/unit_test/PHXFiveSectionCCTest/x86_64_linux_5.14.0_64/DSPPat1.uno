Unison:U1.0c:S5.3;
Pattern DSPPat1 {
Comment = "
 ---- ---- ---- ---- ---- ---- ---- ---- --`
 PPPP PPPP PPPP PPPP PPPP PPPP PPPP PPPP TT
 6655 6655 5554 5554 1110 1110 0000 0000 GG
 3197 2086 5319 4208 5319 4208 7531 6420 12
 ---- ---- ---- ---- ---- ---- ---- ---- --
 BBBB BBBB BBBB BBBB BBBB BBBB BBBB BBBB II
";
Type Logic;
PinList = "Hd1";
PinUsage "Hd1" = D96;
PinUsage "Hd1" = GX;
AliasMap WFCompilerAliasMap;
Default WaveformTable W0;

SendRef Send1 = "P56+P54+P52+P06+P04";


$DSPPat1
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; "Send on P56+P54+P52+P06+P04"
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <SELECT 0>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 224>
*LLLL 0000 LLLL 0000 LLLL 0000 LLLL 0000 xx*;
*LLLL 000D LHLL DD00 LLLL 0000 HHLL DD00 xx*; <NEXT Send1>
*LLLH 000D HLLL DD00 LLLL 0000 LLLL DD00 xx*; <NEXT Send1>
*LLLL 000D LHLL DD00 LLLL 0000 LHLL DD00 xx*; <NEXT Send1>
*LLLL 000D HLLL DD00 LLLL 0000 HLLL DD00 xx*; <NEXT Send1>
*ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ xx*; <RPT 26>
$EndSA
*ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ xx*; <RPT 10>
$LAST
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
}
