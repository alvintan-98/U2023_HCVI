Unison:U1.0c:S5.3;
Pattern Pat3_Flags {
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

$Pat3_Flags_F1_st
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*ZZZZ xxxx xxxx 1111 xxxx ZZZZ xxxx 1111 xx*; <RPT 2>
*ZSZS xxxx xxxx 0000 xxxx oNoN xxxx 0000 xx*;
*zZzZ xxxx xxxx 0001 xxxx OoOo xxxx 0001 xx*;
*NzNz xxxx xxxx 0010 xxxx nOnO xxxx 0010 xx*;
*oNoN xxxx xxxx 0011 xxxx snsn xxxx 0011 xx*; <SETFLAG (F1)>
*OoOo xxxx xxxx 0100 xxxx SsSs xxxx 0100 xx*;
*nOnO xxxx xxxx 0101 xxxx ZSZS xxxx 0101 xx*;
*snsn xxxx xxxx 0110 xxxx zZzZ xxxx 0110 xx*;
*SsSs xxxx xxxx 0111 xxxx NzNz xxxx 0111 xx*;
*ZSZS xxxx xxxx 1000 xxxx oNoN xxxx 1000 xx*;
*zZzZ xxxx xxxx 1001 xxxx OoOo xxxx 1001 xx*;
*NzNz xxxx xxxx 1010 xxxx nOnO xxxx 1010 xx*;
*oNoN xxxx xxxx 1011 xxxx snsn xxxx 1011 xx*;
*OoOo xxxx xxxx 1100 xxxx SsSs xxxx 1100 xx*;
*nOnO xxxx xxxx 1101 xxxx ZSZS xxxx 1101 xx*;
*snsn xxxx xxxx 1110 xxxx zZzZ xxxx 1110 xx*;
*SsSs xxxx xxxx 1111 xxxx NzNz xxxx 1111 xx*;
*ZZZZ xxxx xxxx 0000 xxxx ZZZZ xxxx 0000 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
$LoopFlagF1
*0000 xxxx xxxx 0000 xxxx 1111 xxxx 1111 xx*; <RPT 2>
*1111 HHHH HHHH 1111 LLLL 0000 LLLL 0000 xx*;
*1110 HHHL HHHL 1110 LLLH 0001 LLLH 0001 xx*;
*1101 HHLH HHLH 1101 LLHL 0010 LLHL 0010 xx*;
*1100 HHLL HHLL 1100 LLHH 0011 LLHH 0011 xx*;
*1011 HLHH HLHH 1011 LHLL 0100 LHLL 0100 xx*;
*1010 HLHL HLHL 1010 LHLH 0101 LHLH 0101 xx*;
*1001 HLLH HLLH 1001 LHHL 0110 LHHL 0110 xx*;
*1000 HLLL HLLL 1000 LHHH 0111 LHHH 0111 xx*;
*0111 LHHH LHHH 0111 HLLL 1000 HLLL 1000 xx*;
*0110 LHHL LHHL 0110 HLLH 1001 HLLH 1001 xx*;
*0101 LHLH LHLH 0101 HLHL 1010 HLHL 1010 xx*;
*0100 LHLL LHLL 0100 HLHH 1011 HLHH 1011 xx*;
*0011 LLHH LLHH 0011 HHLL 1100 HHLL 1100 xx*;
*0010 LLHL LLHL 0010 HHLH 1101 HHLH 1101 xx*;
*0001 LLLH LLLH 0001 HHHL 1110 HHHL 1110 xx*;
*0000 LLLL LLLL 0000 HHHH 1111 HHHH 1111 xx*;
*1111 xxxx xxxx 1111 xxxx 0000 xxxx 0000 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx 1111 xxxx 1111 0000 xxxx xxxx 0000 xx*; <RPT 2>
*LLLL 0000 LLLL 0000 1111 HHHH HHHH 1111 xx*;
*LLLH 0001 LLLH 0001 1110 HHHL HHHL 1110 xx*;
*LLHL 0010 LLHL 0010 1101 HHLH HHLH 1101 xx*;
*LLHH 0011 LLHH 0011 1100 HHLL HHLL 1100 xx*;
*LHLL 0100 LHLL 0100 1011 HLHH HLHH 1011 xx*;
*LHLH 0101 LHLH 0101 1010 HLHL HLHL 1010 xx*;
*LHHL 0110 LHHL 0110 1001 HLLH HLLH 1001 xx*;
*LHHH 0111 LHHH 0111 1000 HLLL HLLL 1000 xx*;
*HLLL 1000 HLLL 1000 0111 LHHH LHHH 0111 xx*;
*HLLH 1001 HLLH 1001 0110 LHHL LHHL 0110 xx*;
*HLHL 1010 HLHL 1010 0101 LHLH LHLH 0101 xx*;
*HLHH 1011 HLHH 1011 0100 LHLL LHLL 0100 xx*;
*HHLL 1100 HHLL 1100 0011 LLHH LLHH 0011 xx*;
*HHLH 1101 HHLH 1101 0010 LLHL LLHL 0010 xx*;
*HHHL 1110 HHHL 1110 0001 LLLH LLLH 0001 xx*;
*HHHH 1111 HHHH 1111 0000 LLLL LLLL 0000 xx*;
*xxxx 0000 xxxx 0000 1111 xxxx xxxx 1111 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <COND F1>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <CJMP LoopFlagF1>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
$Pat3_Flags_F1_sp
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <STOP_IDLE>

$Pat3_Flags_F2_st
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx ZZZZ xxxx 1111 ZZZZ xxxx xxxx 1111 xx*; <RPT 2>
*xxxx oNoN xxxx 0000 ZSZS xxxx xxxx 0000 xx*;
*xxxx OoOo xxxx 0001 zZzZ xxxx xxxx 0001 xx*;
*xxxx nOnO xxxx 0010 NzNz xxxx xxxx 0010 xx*;
*xxxx snsn xxxx 0011 oNoN xxxx xxxx 0011 xx*; <SETFLAG (F2)>
*xxxx SsSs xxxx 0100 OoOo xxxx xxxx 0100 xx*;
*xxxx ZSZS xxxx 0101 nOnO xxxx xxxx 0101 xx*;
*xxxx zZzZ xxxx 0110 snsn xxxx xxxx 0110 xx*;
*xxxx NzNz xxxx 0111 SsSs xxxx xxxx 0111 xx*;
*xxxx oNoN xxxx 1000 ZSZS xxxx xxxx 1000 xx*;
*xxxx OoOo xxxx 1001 zZzZ xxxx xxxx 1001 xx*;
*xxxx nOnO xxxx 1010 NzNz xxxx xxxx 1010 xx*;
*xxxx snsn xxxx 1011 oNoN xxxx xxxx 1011 xx*;
*xxxx SsSs xxxx 1100 OoOo xxxx xxxx 1100 xx*;
*xxxx ZSZS xxxx 1101 nOnO xxxx xxxx 1101 xx*;
*xxxx zZzZ xxxx 1110 snsn xxxx xxxx 1110 xx*;
*xxxx NzNz xxxx 1111 SsSs xxxx xxxx 1111 xx*;
*xxxx ZZZZ xxxx 0000 ZZZZ xxxx xxxx 0000 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
$LoopFlagF2
*0000 xxxx xxxx 0000 xxxx 1111 xxxx 1111 xx*; <RPT 2>
*1111 HHHH HHHH 1111 LLLL 0000 LLLL 0000 xx*;
*1110 HHHL HHHL 1110 LLLH 0001 LLLH 0001 xx*;
*1101 HHLH HHLH 1101 LLHL 0010 LLHL 0010 xx*;
*1100 HHLL HHLL 1100 LLHH 0011 LLHH 0011 xx*;
*1011 HLHH HLHH 1011 LHLL 0100 LHLL 0100 xx*;
*1010 HLHL HLHL 1010 LHLH 0101 LHLH 0101 xx*;
*1001 HLLH HLLH 1001 LHHL 0110 LHHL 0110 xx*;
*1000 HLLL HLLL 1000 LHHH 0111 LHHH 0111 xx*;
*0111 LHHH LHHH 0111 HLLL 1000 HLLL 1000 xx*;
*0110 LHHL LHHL 0110 HLLH 1001 HLLH 1001 xx*;
*0101 LHLH LHLH 0101 HLHL 1010 HLHL 1010 xx*;
*0100 LHLL LHLL 0100 HLHH 1011 HLHH 1011 xx*;
*0011 LLHH LLHH 0011 HHLL 1100 HHLL 1100 xx*;
*0010 LLHL LLHL 0010 HHLH 1101 HHLH 1101 xx*;
*0001 LLLH LLLH 0001 HHHL 1110 HHHL 1110 xx*;
*0000 LLLL LLLL 0000 HHHH 1111 HHHH 1111 xx*;
*1111 xxxx xxxx 1111 xxxx 0000 xxxx 0000 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx 1111 xxxx 1111 0000 xxxx xxxx 0000 xx*; <RPT 2>
*LLLL 0000 LLLL 0000 1111 HHHH HHHH 1111 xx*;
*LLLH 0001 LLLH 0001 1110 HHHL HHHL 1110 xx*;
*LLHL 0010 LLHL 0010 1101 HHLH HHLH 1101 xx*;
*LLHH 0011 LLHH 0011 1100 HHLL HHLL 1100 xx*;
*LHLL 0100 LHLL 0100 1011 HLHH HLHH 1011 xx*;
*LHLH 0101 LHLH 0101 1010 HLHL HLHL 1010 xx*;
*LHHL 0110 LHHL 0110 1001 HLLH HLLH 1001 xx*;
*LHHH 0111 LHHH 0111 1000 HLLL HLLL 1000 xx*;
*HLLL 1000 HLLL 1000 0111 LHHH LHHH 0111 xx*;
*HLLH 1001 HLLH 1001 0110 LHHL LHHL 0110 xx*;
*HLHL 1010 HLHL 1010 0101 LHLH LHLH 0101 xx*;
*HLHH 1011 HLHH 1011 0100 LHLL LHLL 0100 xx*;
*HHLL 1100 HHLL 1100 0011 LLHH LLHH 0011 xx*;
*HHLH 1101 HHLH 1101 0010 LLHL LLHL 0010 xx*;
*HHHL 1110 HHHL 1110 0001 LLLH LLLH 0001 xx*;
*HHHH 1111 HHHH 1111 0000 LLLL LLLL 0000 xx*;
*xxxx 0000 xxxx 0000 1111 xxxx xxxx 1111 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <COND F2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <CJMP LoopFlagF2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
$Pat3_Flags_F2_sp
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <STOP_IDLE>

$Pat3_Flags_F3_st
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*ZZZZ xxxx xxxx 1111 ZZZZ xxxx xxxx 1111 xx*; <RPT 2>
*ZSZS xxxx xxxx 0000 ZSZS xxxx xxxx 0000 xx*;
*zZzZ xxxx xxxx 0001 zZzZ xxxx xxxx 0001 xx*;
*NzNz xxxx xxxx 0010 NzNz xxxx xxxx 0010 xx*;
*oNoN xxxx xxxx 0011 oNoN xxxx xxxx 0011 xx*; <SETFLAG (F3)>
*OoOo xxxx xxxx 0100 OoOo xxxx xxxx 0100 xx*;
*nOnO xxxx xxxx 0101 nOnO xxxx xxxx 0101 xx*;
*snsn xxxx xxxx 0110 snsn xxxx xxxx 0110 xx*;
*SsSs xxxx xxxx 0111 SsSs xxxx xxxx 0111 xx*;
*ZSZS xxxx xxxx 1000 ZSZS xxxx xxxx 1000 xx*;
*zZzZ xxxx xxxx 1001 zZzZ xxxx xxxx 1001 xx*;
*NzNz xxxx xxxx 1010 NzNz xxxx xxxx 1010 xx*;
*oNoN xxxx xxxx 1011 oNoN xxxx xxxx 1011 xx*;
*OoOo xxxx xxxx 1100 OoOo xxxx xxxx 1100 xx*;
*nOnO xxxx xxxx 1101 nOnO xxxx xxxx 1101 xx*;
*snsn xxxx xxxx 1110 snsn xxxx xxxx 1110 xx*;
*SsSs xxxx xxxx 1111 SsSs xxxx xxxx 1111 xx*;
*ZZZZ xxxx xxxx 0000 ZZZZ xxxx xxxx 0000 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
$LoopFlagF3
*0000 xxxx xxxx 0000 xxxx 1111 xxxx 1111 xx*; <RPT 2>
*1111 HHHH HHHH 1111 LLLL 0000 LLLL 0000 xx*;
*1110 HHHL HHHL 1110 LLLH 0001 LLLH 0001 xx*;
*1101 HHLH HHLH 1101 LLHL 0010 LLHL 0010 xx*;
*1100 HHLL HHLL 1100 LLHH 0011 LLHH 0011 xx*;
*1011 HLHH HLHH 1011 LHLL 0100 LHLL 0100 xx*;
*1010 HLHL HLHL 1010 LHLH 0101 LHLH 0101 xx*;
*1001 HLLH HLLH 1001 LHHL 0110 LHHL 0110 xx*;
*1000 HLLL HLLL 1000 LHHH 0111 LHHH 0111 xx*;
*0111 LHHH LHHH 0111 HLLL 1000 HLLL 1000 xx*;
*0110 LHHL LHHL 0110 HLLH 1001 HLLH 1001 xx*;
*0101 LHLH LHLH 0101 HLHL 1010 HLHL 1010 xx*;
*0100 LHLL LHLL 0100 HLHH 1011 HLHH 1011 xx*;
*0011 LLHH LLHH 0011 HHLL 1100 HHLL 1100 xx*;
*0010 LLHL LLHL 0010 HHLH 1101 HHLH 1101 xx*;
*0001 LLLH LLLH 0001 HHHL 1110 HHHL 1110 xx*;
*0000 LLLL LLLL 0000 HHHH 1111 HHHH 1111 xx*;
*1111 xxxx xxxx 1111 xxxx 0000 xxxx 0000 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx 1111 xxxx 1111 0000 xxxx xxxx 0000 xx*; <RPT 2>
*LLLL 0000 LLLL 0000 1111 HHHH HHHH 1111 xx*;
*LLLH 0001 LLLH 0001 1110 HHHL HHHL 1110 xx*;
*LLHL 0010 LLHL 0010 1101 HHLH HHLH 1101 xx*;
*LLHH 0011 LLHH 0011 1100 HHLL HHLL 1100 xx*;
*LHLL 0100 LHLL 0100 1011 HLHH HLHH 1011 xx*;
*LHLH 0101 LHLH 0101 1010 HLHL HLHL 1010 xx*;
*LHHL 0110 LHHL 0110 1001 HLLH HLLH 1001 xx*;
*LHHH 0111 LHHH 0111 1000 HLLL HLLL 1000 xx*;
*HLLL 1000 HLLL 1000 0111 LHHH LHHH 0111 xx*;
*HLLH 1001 HLLH 1001 0110 LHHL LHHL 0110 xx*;
*HLHL 1010 HLHL 1010 0101 LHLH LHLH 0101 xx*;
*HLHH 1011 HLHH 1011 0100 LHLL LHLL 0100 xx*;
*HHLL 1100 HHLL 1100 0011 LLHH LLHH 0011 xx*;
*HHLH 1101 HHLH 1101 0010 LLHL LLHL 0010 xx*;
*HHHL 1110 HHHL 1110 0001 LLLH LLLH 0001 xx*;
*HHHH 1111 HHHH 1111 0000 LLLL LLLL 0000 xx*;
*xxxx 0000 xxxx 0000 1111 xxxx xxxx 1111 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <COND F3>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <CJMP LoopFlagF3>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
$Pat3_Flags_F3_sp
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <STOP_IDLE>

$Pat3_LoopA_10_st
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*ZZZZ xxxx xxxx 1111 xxxx ZZZZ xxxx 1111 xx*; <RPT 2>
*ZSZS xxxx xxxx 0000 xxxx oNoN xxxx 0000 xx*;
*zZzZ xxxx xxxx 0001 xxxx OoOo xxxx 0001 xx*;
*NzNz xxxx xxxx 0010 xxxx nOnO xxxx 0010 xx*;
*oNoN xxxx xxxx 0011 xxxx snsn xxxx 0011 xx*;
*OoOo xxxx xxxx 0100 xxxx SsSs xxxx 0100 xx*;
*nOnO xxxx xxxx 0101 xxxx ZSZS xxxx 0101 xx*;
*snsn xxxx xxxx 0110 xxxx zZzZ xxxx 0110 xx*;
*SsSs xxxx xxxx 0111 xxxx NzNz xxxx 0111 xx*;
*ZSZS xxxx xxxx 1000 xxxx oNoN xxxx 1000 xx*;
*zZzZ xxxx xxxx 1001 xxxx OoOo xxxx 1001 xx*;
*NzNz xxxx xxxx 1010 xxxx nOnO xxxx 1010 xx*;
*oNoN xxxx xxxx 1011 xxxx snsn xxxx 1011 xx*;
*OoOo xxxx xxxx 1100 xxxx SsSs xxxx 1100 xx*;
*nOnO xxxx xxxx 1101 xxxx ZSZS xxxx 1101 xx*;
*snsn xxxx xxxx 1110 xxxx zZzZ xxxx 1110 xx*;
*SsSs xxxx xxxx 1111 xxxx NzNz xxxx 1111 xx*;
*ZZZZ xxxx xxxx 0000 xxxx ZZZZ xxxx 0000 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
$LoopA_10
*0000 xxxx xxxx 0000 xxxx 1111 xxxx 1111 xx*; <LOOPA 10>
*1111 HHHH HHHH 1111 LLLL 0000 LLLL 0000 xx*;
*1110 HHHL HHHL 1110 LLLH 0001 LLLH 0001 xx*;
*1101 HHLH HHLH 1101 LLHL 0010 LLHL 0010 xx*;
*1100 HHLL HHLL 1100 LLHH 0011 LLHH 0011 xx*;
*1011 HLHH HLHH 1011 LHLL 0100 LHLL 0100 xx*;
*1010 HLHL HLHL 1010 LHLH 0101 LHLH 0101 xx*;
*1001 HLLH HLLH 1001 LHHL 0110 LHHL 0110 xx*;
*1000 HLLL HLLL 1000 LHHH 0111 LHHH 0111 xx*;
*0111 LHHH LHHH 0111 HLLL 1000 HLLL 1000 xx*;
*0110 LHHL LHHL 0110 HLLH 1001 HLLH 1001 xx*;
*0101 LHLH LHLH 0101 HLHL 1010 HLHL 1010 xx*;
*0100 LHLL LHLL 0100 HLHH 1011 HLHH 1011 xx*;
*0011 LLHH LLHH 0011 HHLL 1100 HHLL 1100 xx*;
*0010 LLHL LLHL 0010 HHLH 1101 HHLH 1101 xx*;
*0001 LLLH LLLH 0001 HHHL 1110 HHHL 1110 xx*;
*0000 LLLL LLLL 0000 HHHH 1111 HHHH 1111 xx*;
*1111 xxxx xxxx 1111 xxxx 0000 xxxx 0000 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx 1111 xxxx 1111 0000 xxxx xxxx 0000 xx*; <RPT 2>
*LLLL 0000 LLLL 0000 1111 HHHH HHHH 1111 xx*;
*LLLH 0001 LLLH 0001 1110 HHHL HHHL 1110 xx*;
*LLHL 0010 LLHL 0010 1101 HHLH HHLH 1101 xx*;
*LLHH 0011 LLHH 0011 1100 HHLL HHLL 1100 xx*;
*LHLL 0100 LHLL 0100 1011 HLHH HLHH 1011 xx*;
*LHLH 0101 LHLH 0101 1010 HLHL HLHL 1010 xx*;
*LHHL 0110 LHHL 0110 1001 HLLH HLLH 1001 xx*;
*LHHH 0111 LHHH 0111 1000 HLLL HLLL 1000 xx*;
*HLLL 1000 HLLL 1000 0111 LHHH LHHH 0111 xx*;
*HLLH 1001 HLLH 1001 0110 LHHL LHHL 0110 xx*;
*HLHL 1010 HLHL 1010 0101 LHLH LHLH 0101 xx*;
*HLHH 1011 HLHH 1011 0100 LHLL LHLL 0100 xx*;
*HHLL 1100 HHLL 1100 0011 LLHH LLHH 0011 xx*;
*HHLH 1101 HHLH 1101 0010 LLHL LLHL 0010 xx*;
*HHHL 1110 HHHL 1110 0001 LLLH LLLH 0001 xx*;
*HHHH 1111 HHHH 1111 0000 LLLL LLLL 0000 xx*;
*xxxx 0000 xxxx 0000 1111 xxxx xxxx 1111 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <ENDLOOPA>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
$Pat3_LoopA_10_sp
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <STOP_IDLE>

$Pat3_LoopB_20_st
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx ZZZZ xxxx 1111 ZZZZ xxxx xxxx 1111 xx*; <RPT 2>
*xxxx oNoN xxxx 0000 ZSZS xxxx xxxx 0000 xx*;
*xxxx OoOo xxxx 0001 zZzZ xxxx xxxx 0001 xx*;
*xxxx nOnO xxxx 0010 NzNz xxxx xxxx 0010 xx*;
*xxxx snsn xxxx 0011 oNoN xxxx xxxx 0011 xx*;
*xxxx SsSs xxxx 0100 OoOo xxxx xxxx 0100 xx*;
*xxxx ZSZS xxxx 0101 nOnO xxxx xxxx 0101 xx*;
*xxxx zZzZ xxxx 0110 snsn xxxx xxxx 0110 xx*;
*xxxx NzNz xxxx 0111 SsSs xxxx xxxx 0111 xx*;
*xxxx oNoN xxxx 1000 ZSZS xxxx xxxx 1000 xx*;
*xxxx OoOo xxxx 1001 zZzZ xxxx xxxx 1001 xx*;
*xxxx nOnO xxxx 1010 NzNz xxxx xxxx 1010 xx*;
*xxxx snsn xxxx 1011 oNoN xxxx xxxx 1011 xx*;
*xxxx SsSs xxxx 1100 OoOo xxxx xxxx 1100 xx*;
*xxxx ZSZS xxxx 1101 nOnO xxxx xxxx 1101 xx*;
*xxxx zZzZ xxxx 1110 snsn xxxx xxxx 1110 xx*;
*xxxx NzNz xxxx 1111 SsSs xxxx xxxx 1111 xx*;
*xxxx ZZZZ xxxx 0000 ZZZZ xxxx xxxx 0000 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
$LoopB_20
*0000 xxxx xxxx 0000 xxxx 1111 xxxx 1111 xx*; <LOOPB 20>
*1111 HHHH HHHH 1111 LLLL 0000 LLLL 0000 xx*;
*1110 HHHL HHHL 1110 LLLH 0001 LLLH 0001 xx*;
*1101 HHLH HHLH 1101 LLHL 0010 LLHL 0010 xx*;
*1100 HHLL HHLL 1100 LLHH 0011 LLHH 0011 xx*;
*1011 HLHH HLHH 1011 LHLL 0100 LHLL 0100 xx*;
*1010 HLHL HLHL 1010 LHLH 0101 LHLH 0101 xx*;
*1001 HLLH HLLH 1001 LHHL 0110 LHHL 0110 xx*;
*1000 HLLL HLLL 1000 LHHH 0111 LHHH 0111 xx*;
*0111 LHHH LHHH 0111 HLLL 1000 HLLL 1000 xx*;
*0110 LHHL LHHL 0110 HLLH 1001 HLLH 1001 xx*;
*0101 LHLH LHLH 0101 HLHL 1010 HLHL 1010 xx*;
*0100 LHLL LHLL 0100 HLHH 1011 HLHH 1011 xx*;
*0011 LLHH LLHH 0011 HHLL 1100 HHLL 1100 xx*;
*0010 LLHL LLHL 0010 HHLH 1101 HHLH 1101 xx*;
*0001 LLLH LLLH 0001 HHHL 1110 HHHL 1110 xx*;
*0000 LLLL LLLL 0000 HHHH 1111 HHHH 1111 xx*;
*1111 xxxx xxxx 1111 xxxx 0000 xxxx 0000 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx 1111 xxxx 1111 0000 xxxx xxxx 0000 xx*; <RPT 2>
*LLLL 0000 LLLL 0000 1111 HHHH HHHH 1111 xx*;
*LLLH 0001 LLLH 0001 1110 HHHL HHHL 1110 xx*;
*LLHL 0010 LLHL 0010 1101 HHLH HHLH 1101 xx*;
*LLHH 0011 LLHH 0011 1100 HHLL HHLL 1100 xx*;
*LHLL 0100 LHLL 0100 1011 HLHH HLHH 1011 xx*;
*LHLH 0101 LHLH 0101 1010 HLHL HLHL 1010 xx*;
*LHHL 0110 LHHL 0110 1001 HLLH HLLH 1001 xx*;
*LHHH 0111 LHHH 0111 1000 HLLL HLLL 1000 xx*;
*HLLL 1000 HLLL 1000 0111 LHHH LHHH 0111 xx*;
*HLLH 1001 HLLH 1001 0110 LHHL LHHL 0110 xx*;
*HLHL 1010 HLHL 1010 0101 LHLH LHLH 0101 xx*;
*HLHH 1011 HLHH 1011 0100 LHLL LHLL 0100 xx*;
*HHLL 1100 HHLL 1100 0011 LLHH LLHH 0011 xx*;
*HHLH 1101 HHLH 1101 0010 LLHL LLHL 0010 xx*;
*HHHL 1110 HHHL 1110 0001 LLLH LLLH 0001 xx*;
*HHHH 1111 HHHH 1111 0000 LLLL LLLL 0000 xx*;
*xxxx 0000 xxxx 0000 1111 xxxx xxxx 1111 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <ENDLOOPB>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
$Pat3_LoopB_20_sp
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <STOP_IDLE>

$Pat3_LoopA_30_st
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*ZZZZ xxxx xxxx 1111 ZZZZ xxxx xxxx 1111 xx*; <RPT 2>
*ZSZS xxxx xxxx 0000 ZSZS xxxx xxxx 0000 xx*;
*zZzZ xxxx xxxx 0001 zZzZ xxxx xxxx 0001 xx*;
*NzNz xxxx xxxx 0010 NzNz xxxx xxxx 0010 xx*;
*oNoN xxxx xxxx 0011 oNoN xxxx xxxx 0011 xx*;
*OoOo xxxx xxxx 0100 OoOo xxxx xxxx 0100 xx*;
*nOnO xxxx xxxx 0101 nOnO xxxx xxxx 0101 xx*;
*snsn xxxx xxxx 0110 snsn xxxx xxxx 0110 xx*;
*SsSs xxxx xxxx 0111 SsSs xxxx xxxx 0111 xx*;
*ZSZS xxxx xxxx 1000 ZSZS xxxx xxxx 1000 xx*;
*zZzZ xxxx xxxx 1001 zZzZ xxxx xxxx 1001 xx*;
*NzNz xxxx xxxx 1010 NzNz xxxx xxxx 1010 xx*;
*oNoN xxxx xxxx 1011 oNoN xxxx xxxx 1011 xx*;
*OoOo xxxx xxxx 1100 OoOo xxxx xxxx 1100 xx*;
*nOnO xxxx xxxx 1101 nOnO xxxx xxxx 1101 xx*;
*snsn xxxx xxxx 1110 snsn xxxx xxxx 1110 xx*;
*SsSs xxxx xxxx 1111 SsSs xxxx xxxx 1111 xx*;
*ZZZZ xxxx xxxx 0000 ZZZZ xxxx xxxx 0000 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
$LoopA_30
*0000 xxxx xxxx 0000 xxxx 1111 xxxx 1111 xx*; <LOOPA 30>
*1111 HHHH HHHH 1111 LLLL 0000 LLLL 0000 xx*;
*1110 HHHL HHHL 1110 LLLH 0001 LLLH 0001 xx*;
*1101 HHLH HHLH 1101 LLHL 0010 LLHL 0010 xx*;
*1100 HHLL HHLL 1100 LLHH 0011 LLHH 0011 xx*;
*1011 HLHH HLHH 1011 LHLL 0100 LHLL 0100 xx*;
*1010 HLHL HLHL 1010 LHLH 0101 LHLH 0101 xx*;
*1001 HLLH HLLH 1001 LHHL 0110 LHHL 0110 xx*;
*1000 HLLL HLLL 1000 LHHH 0111 LHHH 0111 xx*;
*0111 LHHH LHHH 0111 HLLL 1000 HLLL 1000 xx*;
*0110 LHHL LHHL 0110 HLLH 1001 HLLH 1001 xx*;
*0101 LHLH LHLH 0101 HLHL 1010 HLHL 1010 xx*;
*0100 LHLL LHLL 0100 HLHH 1011 HLHH 1011 xx*;
*0011 LLHH LLHH 0011 HHLL 1100 HHLL 1100 xx*;
*0010 LLHL LLHL 0010 HHLH 1101 HHLH 1101 xx*;
*0001 LLLH LLLH 0001 HHHL 1110 HHHL 1110 xx*;
*0000 LLLL LLLL 0000 HHHH 1111 HHHH 1111 xx*;
*1111 xxxx xxxx 1111 xxxx 0000 xxxx 0000 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx 1111 xxxx 1111 0000 xxxx xxxx 0000 xx*; <RPT 2>
*LLLL 0000 LLLL 0000 1111 HHHH HHHH 1111 xx*;
*LLLH 0001 LLLH 0001 1110 HHHL HHHL 1110 xx*;
*LLHL 0010 LLHL 0010 1101 HHLH HHLH 1101 xx*;
*LLHH 0011 LLHH 0011 1100 HHLL HHLL 1100 xx*;
*LHLL 0100 LHLL 0100 1011 HLHH HLHH 1011 xx*;
*LHLH 0101 LHLH 0101 1010 HLHL HLHL 1010 xx*;
*LHHL 0110 LHHL 0110 1001 HLLH HLLH 1001 xx*;
*LHHH 0111 LHHH 0111 1000 HLLL HLLL 1000 xx*;
*HLLL 1000 HLLL 1000 0111 LHHH LHHH 0111 xx*;
*HLLH 1001 HLLH 1001 0110 LHHL LHHL 0110 xx*;
*HLHL 1010 HLHL 1010 0101 LHLH LHLH 0101 xx*;
*HLHH 1011 HLHH 1011 0100 LHLL LHLL 0100 xx*;
*HHLL 1100 HHLL 1100 0011 LLHH LLHH 0011 xx*;
*HHLH 1101 HHLH 1101 0010 LLHL LLHL 0010 xx*;
*HHHL 1110 HHHL 1110 0001 LLLH LLLH 0001 xx*;
*HHHH 1111 HHHH 1111 0000 LLLL LLLL 0000 xx*;
*xxxx 0000 xxxx 0000 1111 xxxx xxxx 1111 xx*; <RPT 2>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <ENDLOOPA>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*;
$Pat3_LoopA_30_sp
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx xx*; <STOP_IDLE>
}
