Purpose: This directory contains various scripts used for PD3x digital instrument debug.


Pattern Memory dumper:
----------------------

    ClearPatMem.py     To clear the pattern memory     > ClearPatMem.py -slot=n -seg=n -start=n -num=n -seed=n -dma

    DumpPatMem.py      To dump the pattern memory      > DumpPatMem.py -slot=n -seg=n -start=n -num=n
                                                       > DumpPatMem.py -slot=n -seg=n -start=n -num=n -disp

    DumpGwidTable.py   To dump the GWID lookup table    
                       used by pattern loader          > DumpGwidTable.py -slot=n -st_tch=n -sp_tch=n -st_loc=n -sp_loc=n

    DumpRptI.py        To dump RPTI lookup table       > DumpRptI.py -slot=n -seg=n -start=n -num=n


Timing dumper:
--------------

   ClearTSets.py      To clear the timeset memory       > ClearTSets.py -slot=n -st_tch=n -sp_tch=n -st_ts=n -sp_ts=n

   DumpTSets.py       To dump the timeset memory        > DumpTSets.py -slot=n -st_tch=n -sp_tch=n -st_ts=n -sp_ts=n
                      To program the timeset memory     > DumpTSets.py -slot=n -st_tch=n -sp_tch=n -st_ts=n -sp_ts=n -tg_tsp=n -tg_stb=n -tg_cstbn=n -tg_per=n 


Burst related dumper: 
---------------------

    DumpBurstInfo.py  To dump segment order table (SOT)  > DumpBurstInfo.py -slot=n -seg=n -start=n -num=n
                      To dump last burst execution info  > DumpBurstInfo.py -slot=n -seg=n -start=-1 -num=n
                      To dump history ram information    > DumpBurstInfo.py -slot=n -seg=n -start=n -num=n -hist_log

    NOTE: BurstDebug.py has not been ported for PD3x and hence should not be used.
#   BurstDebug.py     To abort the pattern burst         > BurstDebug.py -abort
#                     To prime last burst for re-exec    > BurstDebug.py -prime
#                     To generate the TestStart system
#                     level event                        > BurstDebug.py -start
#                                                        > BurstDebug.py -abort -prime -start
#                                                        > BurstDebug.py -slots=9,19.1 -abort -prime -start

Levels:
-------

    DumpLevelsModes.py   To dump levels information      > DumpLevels.py -slot=n -st_tch=n -sp_tch=n -levels -modes
                         To dump levels without modes    > DumpLevels.py -slot=n -st_tch=n -sp_tch=n -levels=1 -modes=0
                         To dump modes without levels    > DumpLevels.py -slot=n -st_tch=n -sp_tch=n -levels=0 -modes=1

