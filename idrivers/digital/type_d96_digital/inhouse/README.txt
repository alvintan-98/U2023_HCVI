Purpose: This directory contains various scripts used for DPIN96 instrument debug.

Note: All developers are encouraged to enhance / update / fix / add new debug scripts.

Guidelines:
Before adding the script, make sure its tested on both DMD and DMDx system.
If a script only works for one version of instrument, make note of it here.
If you write new scripts, make sure the Page register is restored back. Refer to PageHelp.txt for more information.

---------------------------------------------------------------------------
---------------------------------------------------------------------------

Scripts related to Pattern memory:
ClearVmcPat.py                  // Purpose: To clear the VMC pattern memory
DumpVmcPat.py                   // Purpose: To dump the VMC pattern memory
DumpVmcScan.py                  // Purpose: To dump the VMC scan pattern
LoadVmcPat.py                   // Purpose: To fill the VMC pattern memory with all 1s

---------------------------------------------------------------------------

Scripts related to timing information:
DumpPeriods.py                  // Purpose: To dump master clock and FSet/TSet period information
DumpTSets.py                    // Purpose: To dump master clock and TG0/4 marker information

---------------------------------------------------------------------------

Scripts related to burst information:
DumpVmcClc.py                   // Purpose: (a) To dump capture memory log
                                            (b) To dump signal mapping
                                            (c) To dump VLD stream status
                                            (d) To dump vector generator execution information
DumpExecInfo.py                 // Purpose: (a) To display execution information across all installed DD1096 boards
                                            (b) To display event bus setup and event history log
DumpCalRam.py                   // Purpose: To dump calibration (TG_CAL_RAM) table
DumpOmniUram.py                 // Purpose: To dump OMNI URAM table

---------------------------------------------------------------------------

Scripts for PinControl, Enable/Disable control:
ReadPinControl.py               // Purpose: To dump PE_DRV_CNTL setting
UpdatePinControl.py             // Purpose: To update the PE_DRV_CNTL to user defined value
ReadPinDE.py                    // Purpose: To dump TG_EDGES_DIS setting
UpdatePinDE.py                  // Purpose: To update TG_EDGES_DIS to user defined value

---------------------------------------------------------------------------

Scripts for misc. work:
ReadFpgaRev.py                  // Purpose: To print the VMC fpga revisions
UpdateCalRam.py                 // Purpose: To program the CalRam to some known value
DumpVPinMap.py                  // Purpose: To dump virtual pin maps of IC, OMNI0 and OMNI1
UpdateVPinMap.py                // Purpose: To preset the virtual pin map for 1 to 1 mapping (if not programmed)
ReadPipeCnt.py                  // Purpose: To dump and set the IC, OMNO0, OMNI1 pipeline counts

---------------------------------------------------------------------------
---------------------------------------------------------------------------
