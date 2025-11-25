Unison:U1.0c:S5.3;
Pattern DSPPat2 {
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

SendRef Send2 = "P62+P48+P12+P10";


$DSPPat2
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; "Send on P62+P48+P12+P10"
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <SELECT 0>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 224>
*LLLL 0000 LLLL 0000 LLLL 0000 LLLL 0000 xx*;
*LLLL D000 LLLH 000D LHHL 0DD0 LLLL 0000 xx*; <NEXT Send2>
*HLLL D000 LLLL 000D LLLL 0DD0 LLLL 0000 xx*; <NEXT Send2>
*LLLL D000 LLLH 000D LLHL 0DD0 LLLL 0000 xx*; <NEXT Send2>
*HLLL D000 LLLL 000D LHLL 0DD0 LLLL 0000 xx*; <NEXT Send2>
*ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ xx*; <RPT 26>
$EndSA
*ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ xx*; <RPT 10>
$LAST
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
}
