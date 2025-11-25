Unison:U1.0c:S5.3;
Pattern SecD_Pat3_Flags {
Comment = "
 ---- ---- ---- ---- -
 PPPP PPPP PPPP PPPP T
 3222 3222 2211 2211 G
 1975 0864 3197 2086 2
 ---- ---- ---- ---- -
 BBBB BBBB OOOO IIII I
";
Type Logic;
PinList = "SecD_Hd1";
PinUsage "SecD_Hd1" = D96;
PinUsage "SecD_Hd1" = GX;
AliasMap WFCompilerAliasMap;
Default WaveformTable SecD_W0;

$Pat3_Flags_F1_st
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
*xxxx ZZZZ xxxx 1111 x*; <RPT 2>
*xxxx oNoN xxxx 0000 x*;
*xxxx OoOo xxxx 0001 x*;
*xxxx nOnO xxxx 0010 x*;
*xxxx snsn xxxx 0011 x*; <SETFLAG (F1)>
*xxxx SsSs xxxx 0100 x*;
*xxxx ZSZS xxxx 0101 x*;
*xxxx zZzZ xxxx 0110 x*;
*xxxx NzNz xxxx 0111 x*;
*xxxx oNoN xxxx 1000 x*;
*xxxx OoOo xxxx 1001 x*;
*xxxx nOnO xxxx 1010 x*;
*xxxx snsn xxxx 1011 x*;
*xxxx SsSs xxxx 1100 x*;
*xxxx ZSZS xxxx 1101 x*;
*xxxx zZzZ xxxx 1110 x*;
*xxxx NzNz xxxx 1111 x*;
*xxxx ZZZZ xxxx 0000 x*; <RPT 2>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
$LoopFlagF1
*0000 xxxx xxxx 0000 x*; <RPT 2>
*1111 HHHH HHHH 1111 x*;
*1110 HHHL HHHL 1110 x*;
*1101 HHLH HHLH 1101 x*;
*1100 HHLL HHLL 1100 x*;
*1011 HLHH HLHH 1011 x*;
*1010 HLHL HLHL 1010 x*;
*1001 HLLH HLLH 1001 x*;
*1000 HLLL HLLL 1000 x*;
*0111 LHHH LHHH 0111 x*;
*0110 LHHL LHHL 0110 x*;
*0101 LHLH LHLH 0101 x*;
*0100 LHLL LHLL 0100 x*;
*0011 LLHH LLHH 0011 x*;
*0010 LLHL LLHL 0010 x*;
*0001 LLLH LLLH 0001 x*;
*0000 LLLL LLLL 0000 x*;
*1111 xxxx xxxx 1111 x*; <RPT 2>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
*xxxx 1111 xxxx 1111 x*; <RPT 2>
*LLLL 0000 LLLL 0000 x*;
*LLLH 0001 LLLH 0001 x*;
*LLHL 0010 LLHL 0010 x*;
*LLHH 0011 LLHH 0011 x*;
*LHLL 0100 LHLL 0100 x*;
*LHLH 0101 LHLH 0101 x*;
*LHHL 0110 LHHL 0110 x*;
*LHHH 0111 LHHH 0111 x*;
*HLLL 1000 HLLL 1000 x*;
*HLLH 1001 HLLH 1001 x*;
*HLHL 1010 HLHL 1010 x*;
*HLHH 1011 HLHH 1011 x*;
*HHLL 1100 HHLL 1100 x*;
*HHLH 1101 HHLH 1101 x*;
*HHHL 1110 HHHL 1110 x*;
*HHHH 1111 HHHH 1111 x*;
*xxxx 0000 xxxx 0000 x*; <RPT 2>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <COND F1>
*xxxx xxxx xxxx xxxx x*; <CJMP LoopFlagF1>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
$Pat3_Flags_F1_sp
*xxxx xxxx xxxx xxxx x*; <STOP_IDLE>

$Pat3_Flags_F2_st
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
*ZZZZ xxxx xxxx 1111 x*; <RPT 2>
*ZSZS xxxx xxxx 0000 x*;
*zZzZ xxxx xxxx 0001 x*;
*NzNz xxxx xxxx 0010 x*;
*oNoN xxxx xxxx 0011 x*; <SETFLAG (F2)>
*OoOo xxxx xxxx 0100 x*;
*nOnO xxxx xxxx 0101 x*;
*snsn xxxx xxxx 0110 x*;
*SsSs xxxx xxxx 0111 x*;
*ZSZS xxxx xxxx 1000 x*;
*zZzZ xxxx xxxx 1001 x*;
*NzNz xxxx xxxx 1010 x*;
*oNoN xxxx xxxx 1011 x*;
*OoOo xxxx xxxx 1100 x*;
*nOnO xxxx xxxx 1101 x*;
*snsn xxxx xxxx 1110 x*;
*SsSs xxxx xxxx 1111 x*;
*ZZZZ xxxx xxxx 0000 x*; <RPT 2>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
$LoopFlagF2
*0000 xxxx xxxx 0000 x*; <RPT 2>
*1111 HHHH HHHH 1111 x*;
*1110 HHHL HHHL 1110 x*;
*1101 HHLH HHLH 1101 x*;
*1100 HHLL HHLL 1100 x*;
*1011 HLHH HLHH 1011 x*;
*1010 HLHL HLHL 1010 x*;
*1001 HLLH HLLH 1001 x*;
*1000 HLLL HLLL 1000 x*;
*0111 LHHH LHHH 0111 x*;
*0110 LHHL LHHL 0110 x*;
*0101 LHLH LHLH 0101 x*;
*0100 LHLL LHLL 0100 x*;
*0011 LLHH LLHH 0011 x*;
*0010 LLHL LLHL 0010 x*;
*0001 LLLH LLLH 0001 x*;
*0000 LLLL LLLL 0000 x*;
*1111 xxxx xxxx 1111 x*; <RPT 2>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
*xxxx 1111 xxxx 1111 x*; <RPT 2>
*LLLL 0000 LLLL 0000 x*;
*LLLH 0001 LLLH 0001 x*;
*LLHL 0010 LLHL 0010 x*;
*LLHH 0011 LLHH 0011 x*;
*LHLL 0100 LHLL 0100 x*;
*LHLH 0101 LHLH 0101 x*;
*LHHL 0110 LHHL 0110 x*;
*LHHH 0111 LHHH 0111 x*;
*HLLL 1000 HLLL 1000 x*;
*HLLH 1001 HLLH 1001 x*;
*HLHL 1010 HLHL 1010 x*;
*HLHH 1011 HLHH 1011 x*;
*HHLL 1100 HHLL 1100 x*;
*HHLH 1101 HHLH 1101 x*;
*HHHL 1110 HHHL 1110 x*;
*HHHH 1111 HHHH 1111 x*;
*xxxx 0000 xxxx 0000 x*; <RPT 2>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <COND F2>
*xxxx xxxx xxxx xxxx x*; <CJMP LoopFlagF2>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
$Pat3_Flags_F2_sp
*xxxx xxxx xxxx xxxx x*; <STOP_IDLE>

$Pat3_Flags_F3_st
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
*xxxx ZZZZ xxxx 1111 x*; <RPT 2>
*xxxx oNoN xxxx 0000 x*;
*xxxx OoOo xxxx 0001 x*;
*xxxx nOnO xxxx 0010 x*;
*xxxx snsn xxxx 0011 x*; <SETFLAG (F3)>
*xxxx SsSs xxxx 0100 x*;
*xxxx ZSZS xxxx 0101 x*;
*xxxx zZzZ xxxx 0110 x*;
*xxxx NzNz xxxx 0111 x*;
*xxxx oNoN xxxx 1000 x*;
*xxxx OoOo xxxx 1001 x*;
*xxxx nOnO xxxx 1010 x*;
*xxxx snsn xxxx 1011 x*;
*xxxx SsSs xxxx 1100 x*;
*xxxx ZSZS xxxx 1101 x*;
*xxxx zZzZ xxxx 1110 x*;
*xxxx NzNz xxxx 1111 x*;
*xxxx ZZZZ xxxx 0000 x*; <RPT 2>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
$LoopFlagF3
*0000 xxxx xxxx 0000 x*; <RPT 2>
*1111 HHHH HHHH 1111 x*;
*1110 HHHL HHHL 1110 x*;
*1101 HHLH HHLH 1101 x*;
*1100 HHLL HHLL 1100 x*;
*1011 HLHH HLHH 1011 x*;
*1010 HLHL HLHL 1010 x*;
*1001 HLLH HLLH 1001 x*;
*1000 HLLL HLLL 1000 x*;
*0111 LHHH LHHH 0111 x*;
*0110 LHHL LHHL 0110 x*;
*0101 LHLH LHLH 0101 x*;
*0100 LHLL LHLL 0100 x*;
*0011 LLHH LLHH 0011 x*;
*0010 LLHL LLHL 0010 x*;
*0001 LLLH LLLH 0001 x*;
*0000 LLLL LLLL 0000 x*;
*1111 xxxx xxxx 1111 x*; <RPT 2>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
*xxxx 1111 xxxx 1111 x*; <RPT 2>
*LLLL 0000 LLLL 0000 x*;
*LLLH 0001 LLLH 0001 x*;
*LLHL 0010 LLHL 0010 x*;
*LLHH 0011 LLHH 0011 x*;
*LHLL 0100 LHLL 0100 x*;
*LHLH 0101 LHLH 0101 x*;
*LHHL 0110 LHHL 0110 x*;
*LHHH 0111 LHHH 0111 x*;
*HLLL 1000 HLLL 1000 x*;
*HLLH 1001 HLLH 1001 x*;
*HLHL 1010 HLHL 1010 x*;
*HLHH 1011 HLHH 1011 x*;
*HHLL 1100 HHLL 1100 x*;
*HHLH 1101 HHLH 1101 x*;
*HHHL 1110 HHHL 1110 x*;
*HHHH 1111 HHHH 1111 x*;
*xxxx 0000 xxxx 0000 x*; <RPT 2>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <COND F3>
*xxxx xxxx xxxx xxxx x*; <CJMP LoopFlagF3>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
$Pat3_Flags_F3_sp
*xxxx xxxx xxxx xxxx x*; <STOP_IDLE>

$Pat3_Flags_CpuLoop_st
*xxxx xxxx xxxx xxxx x*; <RPT 20>
*ZZZZ xxxx xxxx 1111 x*;
*ZSZS xxxx xxxx 0000 x*;
*zZzZ xxxx xxxx 0001 x*;
*NzNz xxxx xxxx 0010 x*;
*oNoN xxxx xxxx 0011 x*;
*OoOo xxxx xxxx 0100 x*;
*nOnO xxxx xxxx 0101 x*;
*snsn xxxx xxxx 0110 x*;
*SsSs xxxx xxxx 0111 x*;
*ZSZS xxxx xxxx 1000 x*;
*zZzZ xxxx xxxx 1001 x*;
*NzNz xxxx xxxx 1010 x*;
*oNoN xxxx xxxx 1011 x*;
*OoOo xxxx xxxx 1100 x*;
*nOnO xxxx xxxx 1101 x*;
*snsn xxxx xxxx 1110 x*;
*SsSs xxxx xxxx 1111 x*;
*ZZZZ xxxx xxxx 0000 x*;
*xxxx xxxx xxxx xxxx x*; <RPT 30>
*xxxx xxxx xxxx xxxx x*;
*xxxx 1111 xxxx 1111 x*; <LOOP_CPU>
*0000 xxxx xxxx 0000 x*; <RPT 2>
*1111 HHHH HHHH 1111 x*;
*1110 HHHL HHHL 1110 x*;
*1101 HHLH HHLH 1101 x*;
*1100 HHLL HHLL 1100 x*;
*1011 HLHH HLHH 1011 x*;
*1010 HLHL HLHL 1010 x*;
*1001 HLLH HLLH 1001 x*;
*1000 HLLL HLLL 1000 x*;
*0111 LHHH LHHH 0111 x*;
*0110 LHHL LHHL 0110 x*;
*0101 LHLH LHLH 0101 x*;
*0100 LHLL LHLL 0100 x*;
*0011 LLHH LLHH 0011 x*;
*0010 LLHL LLHL 0010 x*;
*0001 LLLH LLLH 0001 x*;
*0000 LLLL LLLL 0000 x*;
*1111 xxxx xxxx 1111 x*; <RPT 2>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
*xxxx 1111 xxxx 1111 x*; <RPT 2>
*LLLL 0000 LLLL 0000 x*;
*LLLH 0001 LLLH 0001 x*;
*LLHL 0010 LLHL 0010 x*;
*LLHH 0011 LLHH 0011 x*;
*LHLL 0100 LHLL 0100 x*;
*LHLH 0101 LHLH 0101 x*;
*LHHL 0110 LHHL 0110 x*;
*LHHH 0111 LHHH 0111 x*;
*HLLL 1000 HLLL 1000 x*;
*HLLH 1001 HLLH 1001 x*;
*HLHL 1010 HLHL 1010 x*;
*HLHH 1011 HLHH 1011 x*;
*HHLL 1100 HHLL 1100 x*;
*HHLH 1101 HHLH 1101 x*;
*HHHL 1110 HHHL 1110 x*;
*HHHH 1111 HHHH 1111 x*;
*xxxx xxxx xxxx xxxx x*; <ENDLOOP_CPU>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 40>
*xxxx xxxx xxxx xxxx x*;
$Pat3_Flags_CpuLoop_sp
*xxxx xxxx xxxx xxxx x*; <STOP_IDLE>
}
