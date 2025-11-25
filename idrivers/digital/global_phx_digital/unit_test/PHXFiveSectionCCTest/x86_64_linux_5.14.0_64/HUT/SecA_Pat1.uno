Unison:U1.0c:S5.3;
Pattern SecA_Pat1 {
Comment = "
 ---- ---- ---- ---- -
 PPPP PPPP PPPP PPPP T
 1110 1110 0000 0000 G
 5319 4208 7531 6420 1
 ---- ---- ---- ---- -
 BBBB BBBB BBBB BBBB I
";
Type Logic;
PinList = "SecA_Hd1";
PinUsage "SecA_Hd1" = D96;
PinUsage "SecA_Hd1" = GX;
AliasMap WFCompilerAliasMap;
Default WaveformTable SecA_W0;

$SecA_Pat1_st
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 20>
*xxxx ZZZZ xxxx ZZZZ x*; <RPT 5>
*xxxx ZZZZ xxxx ZZZZ x*; <RPT 6>
*xxxx oNoN xxxx oNoN x*;
*xxxx OoOo xxxx OoOo x*;
*xxxx nOnO xxxx nOnO x*;
*xxxx snsn xxxx snsn x*;
*xxxx SsSs xxxx SsSs x*;
*xxxx ZSZS xxxx ZSZS x*;
*xxxx zZzZ xxxx zZzZ x*;
*xxxx NzNz xxxx NzNz x*;
*xxxx oNoN xxxx oNoN x*;
*xxxx OoOo xxxx OoOo x*;
*xxxx nOnO xxxx nOnO x*;
*xxxx snsn xxxx snsn x*;
*xxxx SsSs xxxx SsSs x*;
*xxxx ZSZS xxxx ZSZS x*;
*xxxx zZzZ xxxx zZzZ x*;
*xxxx NzNz xxxx NzNz x*;
*xxxx ZZZZ xxxx ZZZZ x*; <RPT 6>
*xxxx ZZZZ xxxx ZZZZ x*; <RPT 5>
*xxxx xxxx xxxx xxxx x*; <RPT 20>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 10>
*ZZZZ xxxx ZZZZ xxxx x*; <RPT 6>
*ZZZZ xxxx ZZZZ xxxx x*; <RPT 5>
*ZSZS xxxx ZSZS xxxx x*;
*zZzZ xxxx zZzZ xxxx x*;
*NzNz xxxx NzNz xxxx x*;
*oNoN xxxx oNoN xxxx x*;
*OoOo xxxx OoOo xxxx x*;
*nOnO xxxx nOnO xxxx x*;
*snsn xxxx snsn xxxx x*;
*SsSs xxxx SsSs xxxx x*;
*ZSZS xxxx ZSZS xxxx x*;
*zZzZ xxxx zZzZ xxxx x*;
*NzNz xxxx NzNz xxxx x*;
*oNoN xxxx oNoN xxxx x*;
*OoOo xxxx OoOo xxxx x*;
*nOnO xxxx nOnO xxxx x*;
*snsn xxxx snsn xxxx x*;
*SsSs xxxx SsSs xxxx x*;
*ZZZZ xxxx ZZZZ xxxx x*; <RPT 5>
*ZZZZ xxxx ZZZZ xxxx x*; <RPT 6>
*xxxx xxxx xxxx xxxx x*; <RPT 20>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 20>
$SecA_Pat1_sp
*xxxx xxxx xxxx xxxx x*; <STOP_IDLE>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*;

$SecA_Pat1_CpuLoop_st
*xxxx xxxx xxxx xxxx x*; <RPT 30>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <LOOP_CPU>
*xxxx ZZZZ xxxx ZZZZ x*; <RPT 6>
*xxxx oNoN xxxx oNoN x*;
*xxxx OoOo xxxx OoOo x*;
*xxxx nOnO xxxx nOnO x*;
*xxxx snsn xxxx snsn x*;
*xxxx SsSs xxxx SsSs x*;
*xxxx ZSZS xxxx ZSZS x*;
*xxxx zZzZ xxxx zZzZ x*;
*xxxx NzNz xxxx NzNz x*;
*xxxx oNoN xxxx oNoN x*;
*xxxx OoOo xxxx OoOo x*;
*xxxx nOnO xxxx nOnO x*;
*xxxx snsn xxxx snsn x*;
*xxxx SsSs xxxx SsSs x*;
*xxxx ZSZS xxxx ZSZS x*;
*xxxx zZzZ xxxx zZzZ x*;
*xxxx NzNz xxxx NzNz x*;
*xxxx ZZZZ xxxx ZZZZ x*;
*xxxx ZZZZ xxxx ZZZZ x*;
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*;
*ZZZZ xxxx ZZZZ xxxx x*;
*ZZZZ xxxx ZZZZ xxxx x*;
*ZSZS xxxx ZSZS xxxx x*;
*zZzZ xxxx zZzZ xxxx x*;
*NzNz xxxx NzNz xxxx x*;
*oNoN xxxx oNoN xxxx x*;
*OoOo xxxx OoOo xxxx x*;
*nOnO xxxx nOnO xxxx x*;
*snsn xxxx snsn xxxx x*;
*SsSs xxxx SsSs xxxx x*;
*ZSZS xxxx ZSZS xxxx x*;
*zZzZ xxxx zZzZ xxxx x*;
*NzNz xxxx NzNz xxxx x*;
*oNoN xxxx oNoN xxxx x*;
*OoOo xxxx OoOo xxxx x*;
*nOnO xxxx nOnO xxxx x*;
*snsn xxxx snsn xxxx x*;
*SsSs xxxx SsSs xxxx x*;
*ZZZZ xxxx ZZZZ xxxx x*;
*xxxx xxxx xxxx xxxx x*; <ENDLOOP_CPU>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 40>
*xxxx xxxx xxxx xxxx x*;
$SecA_Pat1_CpuLoop_sp
*xxxx xxxx xxxx xxxx x*; <STOP_IDLE>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*;
}
