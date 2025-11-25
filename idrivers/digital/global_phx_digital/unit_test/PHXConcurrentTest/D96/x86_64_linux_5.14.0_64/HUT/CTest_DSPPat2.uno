Unison:U1.0c:S5.3;
Pattern DSPPat2 {
Comment = "
 ---- ---- ---- ---- ---- ---- ---- ---- --`
 PPPP PPPP PPPP PPPP PPPP PPPP PPPP PPPP TT
 3222 3222 2211 2211 1110 1110 0000 0000 GG
 1975 0864 3197 2086 5319 4208 7531 6420 12
 ---- ---- ---- ---- ---- ---- ---- ---- --
 BBBB BBBB BBBB BBBB BBBB BBBB BBBB BBBB II
";
Type Logic;
PinList = "Hd1";
PinUsage "Hd1" = D96;
AliasMap WFCompilerAliasMap;
Default WaveformTable W0;

SendRef Send2 = "P30+P16+P12+P10";


$DSPPat2
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; "Send on P30+P16+P12+P10"
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <SELECT 0>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 96>
*LLLL 0000 LLLL 0000 LLLL 0000 LLLL 0000 xx*;
*LLLL 0000 LLLH 0000 LHHL 0000 LLLL 0000 xx*; <NEXT Send2>
*HLLL 0000 LLLL 0000 LLLL 0000 LLLL 0000 xx*; <NEXT Send2>
*LLLL 0000 LLLH 0000 LLHL 0000 LLLL 0000 xx*; <NEXT Send2>
*HLLL 0000 LLLL 0000 LHLL 0000 LLLL 0000 xx*; <NEXT Send2>
*ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ xx*; <RPT 26>
$EndSA
*ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ xx*; <RPT 10>
$LAST
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
}
