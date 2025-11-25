Unison:U1.0c:S5.3;
Pattern SecB_Pat1 {
Comment = "
 ---- ---- ---- ---- -
 PPPP PPPP PPPP PPPP T
 3222 3222 2211 2211 G
 1975 0864 3197 2086 2
 ---- ---- ---- ---- -
 BBBB BBBB BBBB BBBB I
";
Type Logic;
PinList = "SecB_Hd1";
PinUsage "SecB_Hd1" = D96;
PinUsage "SecB_Hd1" = GX;
AliasMap WFCompilerAliasMap;
Default WaveformTable SecB_W0;

$SecB_Pat1_st
*xxxx xxxx xxxx xxxx x*; <RPT 30>
*ZZZZ xxxx ZZZZ xxxx x*; <RPT 10>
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
*ZZZZ xxxx ZZZZ xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*; <RPT 20>
*xxxx ZZZZ xxxx ZZZZ x*; <RPT 12>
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
*xxxx ZZZZ xxxx ZZZZ x*; <RPT 12>
*xxxx xxxx xxxx xxxx x*; <RPT 30>
*ZZZZ xxxx ZZZZ xxxx x*; <RPT 10>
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
*ZZZZ xxxx ZZZZ xxxx x*; <RPT 10>
*xxxx xxxx xxxx xxxx x*; <RPT 40>
$SecB_Pat1_sp
*xxxx xxxx xxxx xxxx x*; <STOP_IDLE>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*;

$SecB_Pat1_CpuLoop_st
*xxxx xxxx xxxx xxxx x*; <RPT 50>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <LOOP_CPU>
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
*xxxx xxxx xxxx xxxx x*;
*xxxx ZZZZ xxxx ZZZZ x*;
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
*xxxx xxxx xxxx xxxx x*; <ENDLOOP_CPU>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*; <RPT 60>
*xxxx xxxx xxxx xxxx x*;
$SecB_Pat1_CpuLoop_sp
*xxxx xxxx xxxx xxxx x*; <STOP_IDLE>
*xxxx xxxx xxxx xxxx x*;
*xxxx xxxx xxxx xxxx x*;
}
