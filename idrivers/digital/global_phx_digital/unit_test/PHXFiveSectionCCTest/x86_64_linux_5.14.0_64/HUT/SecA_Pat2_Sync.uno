Unison:U1.0c:S5.3;
Pattern SecA_Pat2 {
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


$SecA_Pat2
*xxxx xxxx xxxx xxxx 0*; <RPT 10>
*xxxx 1111 xxxx 1111 0*; <RPT 2>
*LLLL 0000 LLLL 0000 0*;
*LLLH 0001 LLLH 0001 0*;
*LLHL 0010 LLHL 0010 0*;
*LLHH 0011 LLHH 0011 0*;
*LHLL 0100 LHLL 0100 0*;
*LHLH 0101 LHLH 0101 0*;
*LHHL 0110 LHHL 0110 0*;
*LHHH 0111 LHHH 0111 0*;
*HLLL 1000 HLLL 1000 0*;
*HLLH 1001 HLLH 1001 0*;
*HLHL 1010 HLHL 1010 0*;
*HLHH 1011 HLHH 1011 0*;
*HHLL 1100 HHLL 1100 0*;
*HHLH 1101 HHLH 1101 1*; "trigger here"
*HHHL 1110 HHHL 1110 0*;
*HHHH 1111 HHHH 1111 0*;
*xxxx 0000 xxxx 0000 0*; <RPT 2>
*xxxx xxxx xxxx xxxx 0*; <RPT 10>
*ZZZZ xxxx xxxx 1111 0*; <RPT 2>
*ZSZS xxxx xxxx 0000 0*;
*zZzZ xxxx xxxx 0001 0*;
*NzNz xxxx xxxx 0010 0*;
*oNoN xxxx xxxx 0011 0*;
*OoOo xxxx xxxx 0100 0*;
*nOnO xxxx xxxx 0101 0*;
*snsn xxxx xxxx 0110 0*;
*SsSs xxxx xxxx 0111 0*;
*ZSZS xxxx xxxx 1000 0*;
*zZzZ xxxx xxxx 1001 0*;
*NzNz xxxx xxxx 1010 0*;
*oNoN xxxx xxxx 1011 0*;
*OoOo xxxx xxxx 1100 0*;
*nOnO xxxx xxxx 1101 0*;
*snsn xxxx xxxx 1110 0*;
*SsSs xxxx xxxx 1111 0*;
*ZZZZ xxxx xxxx 0000 0*; <RPT 2>
*xxxx xxxx xxxx xxxx 0*; <RPT 10>
*0000 xxxx xxxx 0000 0*; <RPT 2>
*1111 HHHH HHHH 1111 0*;
*1110 HHHL HHHL 1110 0*;
*1101 HHLH HHLH 1101 0*;
*1100 HHLL HHLL 1100 0*;
*1011 HLHH HLHH 1011 1*; "trigger here"
*1010 HLHL HLHL 1010 0*;
*1001 HLLH HLLH 1001 0*;
*1000 HLLL HLLL 1000 0*;
*0111 LHHH LHHH 0111 0*;
*0110 LHHL LHHL 0110 0*;
*0101 LHLH LHLH 0101 0*;
*0100 LHLL LHLL 0100 0*;
*0011 LLHH LLHH 0011 0*;
*0010 LLHL LLHL 0010 0*;
*0001 LLLH LLLH 0001 0*;
*0000 LLLL LLLL 0000 0*;
*1111 xxxx xxxx 1111 0*; <RPT 2>
*xxxx xxxx xxxx xxxx 0*; <RPT 10>
*xxxx ZZZZ xxxx 1111 0*; <RPT 2>
*xxxx ZSZS xxxx 0000 0*;
*xxxx zZzZ xxxx 0001 0*;
*xxxx NzNz xxxx 0010 0*;
*xxxx oNoN xxxx 0011 0*;
*xxxx OoOo xxxx 0100 0*;
*xxxx nOnO xxxx 0101 0*;
*xxxx snsn xxxx 0110 0*;
*xxxx SsSs xxxx 0111 0*;
*xxxx ZSZS xxxx 1000 0*;
*xxxx zZzZ xxxx 1001 0*;
*xxxx NzNz xxxx 1010 0*;
*xxxx oNoN xxxx 1011 0*;
*xxxx OoOo xxxx 1100 0*;
*xxxx nOnO xxxx 1101 0*;
*xxxx snsn xxxx 1110 0*;
*xxxx SsSs xxxx 1111 0*;
*xxxx ZZZZ xxxx 0000 0*; <RPT 2>
*xxxx xxxx xxxx xxxx 0*; <RPT 10>
*xxxx 1111 xxxx 1111 0*; <RPT 2>
*LLLL 0000 LLLL 0000 0*;
*LLLH 0001 LLLH 0001 0*;
*LLHL 0010 LLHL 0010 0*;
*LLHH 0011 LLHH 0011 0*;
*LHLL 0100 LHLL 0100 0*;
*LHLH 0101 LHLH 0101 0*;
*LHHL 0110 LHHL 0110 0*;
*LHHH 0111 LHHH 0111 0*;
*HLLL 1000 HLLL 1000 1*; "trigger here"
*HLLH 1001 HLLH 1001 0*;
*HLHL 1010 HLHL 1010 0*;
*HLHH 1011 HLHH 1011 0*;
*HHLL 1100 HHLL 1100 0*;
*HHLH 1101 HHLH 1101 0*;
*HHHL 1110 HHHL 1110 0*;
*HHHH 1111 HHHH 1111 0*;
*xxxx 0000 xxxx 0000 0*; <RPT 2>
*xxxx xxxx xxxx xxxx 0*; <RPT 10>
*0000 xxxx xxxx 0000 0*; <RPT 2>
*1111 HHHH HHHH 1111 0*;
*1110 HHHL HHHL 1110 0*;
*1101 HHLH HHLH 1101 0*;
*1100 HHLL HHLL 1100 0*;
*1011 HLHH HLHH 1011 0*;
*1010 HLHL HLHL 1010 0*;
*1001 HLLH HLLH 1001 0*;
*1000 HLLL HLLL 1000 0*;
*0111 LHHH LHHH 0111 0*;
*0110 LHHL LHHL 0110 0*;
*0101 LHLH LHLH 0101 0*;
*0100 LHLL LHLL 0100 0*;
*0011 LLHH LLHH 0011 0*;
*0010 LLHL LLHL 0010 0*;
*0001 LLLH LLLH 0001 0*;
*0000 LLLL LLLL 0000 0*;
*1111 xxxx xxxx 1111 0*; <RPT 2>
*xxxx xxxx xxxx xxxx 0*; <RPT 10>
$LAST
*xxxx xxxx xxxx xxxx 0*;
}
