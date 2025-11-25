Unison:U1.0c:S5.3;
Pattern DummyLogicPattern {
Comment = "
 ---- ---- ---- ---- -
 PPPP PPPP PPPP PPPP T
 1110 1110 0000 0000 G
 5319 4208 7531 6420 1
 ---- ---- ---- ---- -
";
Type Logic;
PinList = "SecA_Hd1";
PinUsage "SecA_Hd1" = D96;
PinUsage "SecA_Hd1" = GX;
AliasMap WFCompilerAliasMap;
Default WaveformTable T1;

$DummyLogicPattern
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*; <RPT 11>
*xxxx xxxx xxxx xxxx x*; <RPT 12>
*xxxx xxxx xxxx xxxx x*; <RPT 13>
*xxxx xxxx xxxx xxxx x*; <RPT 14>
*xxxx xxxx xxxx xxxx x*; <RPT 15>
*xxxx xxxx xxxx xxxx x*; <RPT 16>
*xxxx xxxx xxxx xxxx x*; <RPT 17>
*xxxx xxxx xxxx xxxx x*; <RPT 18>
*xxxx xxxx xxxx xxxx x*; <RPT 19>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x* T2; <RPT 10>
*xxxx xxxx xxxx xxxx x* T2; <RPT 11>
*xxxx xxxx xxxx xxxx x* T2; <RPT 12>
*xxxx xxxx xxxx xxxx x* T2; <RPT 13>
*xxxx xxxx xxxx xxxx x* T2; <RPT 14>
*xxxx xxxx xxxx xxxx x* T2; <RPT 15>
*xxxx xxxx xxxx xxxx x* T2; <RPT 16>
*xxxx xxxx xxxx xxxx x* T2; <RPT 17>
*xxxx xxxx xxxx xxxx x* T2; <RPT 18>
*xxxx xxxx xxxx xxxx x* T2; <RPT 19>
$LAST
*xxxx xxxx xxxx xxxx x*;
}
