Purpose: This directory contains various scripts used for GX instrument debug.

Note: All developers are encouraged to enhance / update / fix / add new debug scripts.

---------------------------------------------------------------------------
---------------------------------------------------------------------------

Scripts related to Pattern memory:
ClearPatMem.py                  // Purpose: To clear the pattern memory
                                //          $ ClearPatMem.py -slot=# -seg=# -start=# -num=#
DumpPatMem.py                   // Purpose: (a) To dump the pattern memory
                                //          $ DumpPatMem.py -slot=# -seg=# -start=# -num=#
                                //          $ DumpPatMem.py -slot=# -seg=# -start=# -num=# -disp
                                //          (b) To dump PatSelect per vector
                                //          $ DumpPatMem.py -slot=# -seg=# -start=# -num=# -patsel
DumpGwidTable.py                // Purpose: To dump the GWID lookup table used by pattern loader
                                //          $ DumpGwidTable.py -slot=# -st_tch=# -sp_tch=# -st_loc=# -sp_loc=#

---------------------------------------------------------------------------

Scripts related to timing information:
ClearTSets.py                   // Purpose: To clear the period and marker value
                                //          $ ClearTSets.py -slot=# -st_tch=# -sp_tch=# -st_ts=# -sp_ts=#
DumpTSets.py                    // Purpose: (a) To dump TG low-speed values and high-speed makers (Drive, IOEnable, Strobe) and period value
                                //              $ DumpTSets.py -slot=# -st_tch=# -sp_tch=# -st_ts=# -sp_ts=#
                                //          (b) To dump TG_FMT lookup table
                                //              $ DumpTSets.py -slot=# -st_tch=# -sp_tch=# -tg_fmt
                                //          (c) To dump LTSA to GLTSA map
                                //              $ DumpTSets.py -slot=# -ltsa_map=1
                                //          (d) To dump PatSelect memory table per pin
                                //              $ DumpTSets.py -slot=# -pat_sel
                                //          (e) To dump TGCAL/VARN_SPAN/VERN_FIX_SPAN information
                                //              $ DumpTSets.py -slot=# -st_tch=# -sp_tch=# -tgcal

---------------------------------------------------------------------------

Scripts related to burst information:
DumpRptI.py                     // Purpose: To dump RPTI (repeat indirect) lookup table
                                //          $ DumpRptI.py -slot=# -seg=# -start=# -num=#
DumpBurstInfo.py                // Purpose: (a) To dump segment order table (SOT)
                                //              $ DumpBurstInfo.py -slot=# -seg=# -start=# -num=#
                                //          (b) To dump last burst execution information (without -start option or -start=-1)
                                //              $ DumpBurstInfo.py -slot=# -seg=# -start=-1 -num=#
                                //          (c) To dump history ram information
                                //              $ DumpBurstInfo.py -slot=# -seg=# -start=# -num=# -hist_log
BurstDebug.py                   // Purpose: (a) To abort the pattern burst
                                //              $ BurstDebug.py -abort
                                //          (b) To prime last burst for re-execution
                                //              $ BurstDebug.py -prime
                                //          (c) To generate the TestStart system level event
                                //              $ BurstDebug.py -start
                                //              $ BurstDebug.py -abort -prime -start
                                //              $ BurstDebug.py -slots=9,19.1 -abort -prime -start

---------------------------------------------------------------------------

Scripts related to Levels/PPMU information:
DumpLevels.py                   // Purpose: (a) To dump levels information
                                //              $ DumpLevels.py -slot=# -st_tch=# -sp_tch=#
                                //          (b) To dump levels calibration table
                                //              $ DumpLevels.py -slot=# -st_tch=# -sp_tch=# -cal
DumpPpmu.py                     // Purpose: (a) To dump PPMU information
                                //              $ DumpPpmu.py -slot=# -st_tch=# -sp_tch=#
                                //          (b) To dump PPMU calibration table
                                //              $ DumpPpmu.py -slot=# -st_tch=# -sp_tch=# -cal

---------------------------------------------------------------------------

Utility script:
PlayCommands.py                 // Purpose: To execute read/write commands from play script and execute.
                                //          $ PlayCommands.py -file=PlayList1.play
GXUtility.py                    // Purpose: (a) To display RTD values
                                //              $ GXUtility.py -slot=# -st_tch=# -sp_tch=# -disp_rtd
                                //          (b) To enable / disable loopback debug mode (only works on Spearlet)
                                //              $ GXUtility.py -slot=# -st_tch=# -sp_tch=# -enable_loopback // OR -disable_loopback
                                //          (c) To enable / disable register trace (must have enabled using SIM_TRACE_FILE)
                                //              $ GXUtility.py -slot=# -st_tch=# -sp_tch=# -enable_trace // OR -disable_trace
                                //          (d) To display the low-speed information
                                //              $ GXUtility.py -slot=# -st_tch=# -sp_tch=# -disp_ls
                                //          (e) To execute specific test (e.g., dispEVMAP)
                                //              $ GXUtility.py -slot=# -testname=dispEVMAP

---------------------------------------------------------------------------

CAP script:
----------
gx1xcap GX1x.DIGITAL help        // Purpose: To display usage help on GX1x.DIGITAL CAP port
gx1xcap GX1x.DIGITAL devicesetup // Purpose: To display GX1x digital DeviceSetup cache

gx1xcap GX1x.VI help             // Purpose: To display usage help on GX1x.VI CAP port
gx1xcap GX1x.VI devicesetup      // Purpose: To display GX1x vi/ppmu DeviceSetup cache

gx1xcap SDU.CBIT help            // Purpose: To display usage help on SDU.CBIT CAP port
gx1xcap SDU.CBIT devicesetup     // Purpose: To display SDU cbit DeviceSetup cache

gx1xcap HDVI.VI help             // Purpose: To display usage help on HDVI.VI CAP port
gx1xcap HDVI.VI devicesetup      // Purpose: To display HDVI vi DeviceSetup cache

gx1xcap DPS1.VI help             // Purpose: To display usage help on DPS1.VI CAP port
gx1xcap DPS1.VI devicesetup      // Purpose: To display DPS1x vi DeviceSetup cache

gx1xcap DPS16.VI help            // Purpose: To display usage help on DPS16.VI CAP port
gx1xcap DPS16.VI devicesetup     // Purpose: To display DPS16 vi DeviceSetup cache

gx1xcap VI1.VI help             // Purpose: To display usage help on VI1.VI CAP port
gx1xcap VI1.VI devicesetup      // Purpose: To display VI1x vi DeviceSetup cache

gx1xcap VIS16.VI help            // Purpose: To display usage help on VIS16.VI CAP port
gx1xcap VIS16.VI devicesetup     // Purpose: To display VIS16 vi DeviceSetup cache

gx1xcap PD3x.DIGITAL help        // Purpose: To display usage help on PD3x.DIGITAL CAP port
gx1xcap PD3x.DIGITAL devicesetup // Purpose: To display PD3x digital DeviceSetup cache

---------------------------------------------------------------------------
---------------------------------------------------------------------------
