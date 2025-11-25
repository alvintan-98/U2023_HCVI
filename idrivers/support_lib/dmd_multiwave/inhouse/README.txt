Purpose: This directory contains various scripts used for Multiwave instrument debug.

Note: All developers are encouraged to enhance / update / fix / add new debug scripts.

---------------------------------------------------------------------------
---------------------------------------------------------------------------

Scripts related to PPMU information:
DumpPpmu.py                     // Purpose: (a) To dump PPMU information
                                //              $ DumpPpmu.py -slot=# -st_tch=# -sp_tch=#
                                //          (b) To dump PPMU calibration table
                                //              $ DumpPpmu.py -slot=# -st_tch=# -sp_tch=# -cal
                                //          (c) To dump V50+ information
                                //              $ DumpPpmu.py -slot=# -st_tch=# -sp_tch=# -v50
                                //          (c) To dump V50+ information of all PMUs
                                //              $ DumpPpmu.py -slot=# -st_tch=# -sp_tch=# -v50=2
                                //          (d) To dump PPMU calibration table and V50+ information
                                //              $ DumpPpmu.py -slot=# -st_tch=# -sp_tch=# -cal -v50

---------------------------------------------------------------------------

Scripts related to Calibration information:
DumpCal.py                      // Purpose: (a) To dump all Calibration table information
                                //              $ DumpCal.py -slot=# -st_tch=# -sp_tch=#

---------------------------------------------------------------------------

Utility script:
PlayCommands.py                 // Purpose: To execute read/write commands from play script and execute.
                                //          $ PlayCommands.py -file=PlayList1.play

---------------------------------------------------------------------------
---------------------------------------------------------------------------
